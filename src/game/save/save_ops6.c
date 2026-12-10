/* Movie arena bump allocator, stream playback entry points and the play loop (ezmpeg playMpeg). */
#include "common.h"
#include "gfx/movie.h"
#include "save/save_ops.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "game/input.h"
#include "game/gfx.h"
#include "sdk/sifdev.h"
#include "sdk/libmpeg.h"
#include "game/save.h"

void MovieAlloc_Init(u32 base, u32 size) {
    movie_arena_bounds.base = base;
    movie_arena_bounds.current = base;
    movie_arena_bounds.limit = base + size - 1;
}

u32 MovieAlloc_Alloc(s32 size, u32 align) {
    u32 aligned = ((movie_arena_bounds.current + align - 1) / align) * align;

    if (movie_arena_bounds.limit < aligned) {
        scePrintf(D_00356940);

        return 0;
    }

    movie_arena_bounds.current = aligned + size;

    return aligned;
}

s32 Movie_PlayFile(const s8 *name, u32 buffer, u32 size, s32 allow_skip) {
    movie_main_thread_id = GetThreadId();
    MovieAlloc_Init(buffer, size);
    movie_work_buffers.idle_stack = (void *)MovieAlloc_Alloc(0x800, 0x40);
    movie_work_buffers.video_stack = (void *)MovieAlloc_Alloc(0x4000, 0x40);
    movie_work_buffers.mpeg_work = (u8 *)MovieAlloc_Alloc(0x13B800, 0x40);
    movie_work_buffers.audio_buf = (u8 *)MovieAlloc_Alloc(0xC000, 0x40);
    movie_work_buffers.stream_data = (u8 *)MovieAlloc_Alloc(0x40000, 0x40);
    movie_work_buffers.stream_tags = (MovieDmaTag *)MovieAlloc_Alloc(0x810, 0x40);
    movie_work_buffers.out_data = (MovieOutPicture *)MovieAlloc_Alloc(0x578000, 0x40);
    movie_work_buffers.out_tag = (MovieOutTag *)MovieAlloc_Alloc(0x29B440, 0x40);
    movie_work_buffers.stamps = (MovieTimeStamp *)MovieAlloc_Alloc(0x3C00, 0x40);
    movie_work_buffers.unk_24 = MovieAlloc_Alloc(0x100, 0x40);
    movie_work_buffers.read_buf = (MovieReadBuffer *)MovieAlloc_Alloc(0x5000C, 0x40);
    Movie_RunStream(name, allow_skip);

    return 0;
}

s32 Movie_RunStream(const s8 *name, s32 allow_skip) {
    char file_path[256];

    sprintf(file_path, D_00356950, name);
    Movie_InitPlayback(file_path);
    Movie_PlayStream(&movie_decoder, movie_work_buffers.read_buf, movie_file_fd, movie_file_size,
            allow_skip);
    Movie_StopPlayback();

    return movie_playback_result;
}

s32 Movie_PlayStream(MovieVideoDecoder *decoder, MovieReadBuffer *read_buf, s32 file_fd,
        s32 file_size, s32 allow_skip) {
    u8 *put_ptr;
    u8 *get_ptr;
    /* unused: retail reserves 32 bytes below the locals */
    s32 frame_pad[8];
    s8 skip = FALSE;
    s8 released = FALSE;
    s32 started = FALSE;
    s32 read_rest = file_size;
    s32 proceed = file_size;

    (void)frame_pad;
    while (proceed >= 5 && MovieVideo_GetState(decoder) != MOVIE_VIDEO_STATE_ENDED) {
        if (allow_skip && !skip && decoder->mpeg.frameCount >= 11) {
            /* retail calls it with no prototype in scope (implicit int) */
            CALL_UNPROTOTYPED(s32, GamePad_Update, (void))();
            PAD_BUTTONS_HELD_LOW = pad_report.held;
            if (!released) {
                released = !(pad_buttons_held & 0x4008);
            } else {
                skip = (pad_buttons_held & 0x4008) != 0;
            }
        }

        if (skip && decoder->mpeg.frameCount >= 16) {
            MovieVideo_Abort(&movie_decoder);
        }

        {
            s32 put_size = MovieReadBuf_BeginPut(read_buf, &put_ptr);

            if (read_rest > 0 && put_size >= 0x10000) {
                s32 read_size = sceRead(file_fd, put_ptr, 0x10000);

                MovieReadBuf_EndPut(read_buf, read_size);
                read_rest -= read_size;
            }
        }
        Movie_Yield();
        {
            s32 get_size = MovieReadBuf_BeginGet(read_buf, &get_ptr);

            if (get_size > 0) {
                s32 used = sceMpegDemuxPssRing(
                        &decoder->mpeg, get_ptr, get_size, (s32)read_buf->data, read_buf->size);

                MovieReadBuf_EndGet(read_buf, used);
                proceed -= used;
            }
        }
        if (!started && MovieAudio_IsPreset(&movie_audio) && MovieOut_IsFull(&movie_out_buffer)) {
            Movie_StartDisplay(1);
            started = TRUE;
            MovieAudio_Start(&movie_audio);
        }
    }

    while (!MovieVideo_Flush(decoder)) {
        Movie_Yield();
    }

    while (!MovieVideo_IsFlushed(decoder) &&
            MovieVideo_GetState(decoder) != MOVIE_VIDEO_STATE_ENDED) {
        Movie_Yield();
    }

    Movie_StopDisplay();
    MovieAudio_Reset(&movie_audio);

    return TRUE;
}
