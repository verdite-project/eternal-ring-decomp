/* Movie thread yield helper and playback setup (ezmpeg initAll). */
#include "common.h"
#include "sdk/eekernel.h"
#include "save/save_ops.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/save.h"

void Movie_Yield(void) {
    RotateThreadReadyQueue(0);
}

/* the linker-defined small-data base; no SDK header declares it */
extern void *_gp;

void Movie_InitPlayback(char *file_path) {
    struct ThreadParam param;
    s32 i;

    *D_CTRL = *D_CTRL | 3;
    *D_STAT = 4;
    MovieReadBuf_Init(movie_work_buffers.read_buf);
    MovieDisplay_Init(&movie_display, 0, 0, 640, 448, 640, 448);
    MovieDisplay_Clear(&movie_display, 0);
    MovieVideo_Init(&movie_decoder, movie_work_buffers.mpeg_work, 0x13B800,
            movie_work_buffers.stream_data, movie_work_buffers.stream_tags, 0x80,
            movie_work_buffers.stamps, 0x280);
    MovieAudio_Init(&movie_audio, movie_work_buffers.audio_buf, 0xC000, 0x6000);
    MovieVideo_SetStream(&movie_decoder, 0, 0, Movie_VideoCallback, movie_work_buffers.read_buf);
    MovieVideo_SetStream(&movie_decoder, 2, 0, Movie_AudioCallback, movie_work_buffers.read_buf);
    /* retail calls it with no prototype in scope (implicit int) */
    CALL_UNPROTOTYPED(s32, MovieOut_Init, (MovieOutBuffer *, u32, MovieOutTag *, s32))(
            &movie_out_buffer,
            ((u32)movie_work_buffers.out_data & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS,
            movie_work_buffers.out_tag, 5);
    for (i = 0; i < movie_out_buffer.size; i++) {
        MovieDisplay_BuildFieldPackets(&movie_display,
                (u32)movie_out_buffer.tag[i].field_packets[0], (u32)&movie_out_buffer.data[i], 0);
        MovieDisplay_BuildFieldPackets(&movie_display,
                (u32)movie_out_buffer.tag[i].field_packets[1], (u32)&movie_out_buffer.data[i], 1);
    }

    param.entry = Movie_IdleThread;
    param.stack = movie_work_buffers.idle_stack;
    param.stackSize = 0x800;
    param.initPriority = 0;
    param.gpReg = &_gp;
    param.option = 0;
    movie_idle_thread_id = CreateThread(&param);
    StartThread(movie_idle_thread_id, NULL);
    param.entry = MovieVideo_Main;
    param.stack = movie_work_buffers.video_stack;
    param.stackSize = 0x4000;
    param.initPriority = 0;
    param.gpReg = &_gp;
    param.option = 0;
    movie_video_thread_id = CreateThread(&param);
    StartThread(movie_video_thread_id, &movie_decoder);
    movie_file_fd = Movie_OpenFileWithSize(file_path, &movie_file_size);
    if (movie_file_fd < 0) {
        Movie_DebugPrint("File open error\n");
        Exit(1);
    }

    movie_decoder.intc_handler = AddIntcHandler(2, Movie_VblankHandler, 0);
    EnableIntc(2);
    movie_decoder.dmac_handler = AddDmacHandler(2, Movie_GifDmaHandler, 0);
    EnableDmac(2);
}
