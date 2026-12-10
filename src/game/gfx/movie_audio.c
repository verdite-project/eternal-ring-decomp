/* SPU2 IOP audio ring buffer and PCM DMA streaming (audioDec*). */
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"
#include "sdk/sifrpc.h"
#include "game/gfx.h"

int MovieAudio_Init(MovieAudio *audio, u8 *data, int size, int iop_buffer_size) {
    int iop_block;

    audio->state = MOVIE_AUDIO_STATE_INIT;
    audio->header_count = 0;
    audio->put = 0;
    audio->count = 0;
    audio->total_bytes = 0;
    audio->total_bytes_sent = 0;
    audio->iop_last_pos = 0;
    audio->data = data;
    audio->size = size;
    audio->iop_buffer_size = iop_buffer_size;
    iop_block = sceSifAllocIopHeap(iop_buffer_size);
    audio->iop_buffer = iop_block;
    if (iop_block < 0) {
        scePrintf("Cannot allocate IOP memory\n");

        return 0;
    }

    scePrintf("Allocate IOP memory 0x%08x\n", iop_block);

    return 1;
}

void MovieAudio_Reset(MovieAudio *audio) {
    sceSdRemote(1, 0x8010, 0x980, 0);
    sceSdRemote(1, 0x8010, 0xA80, 0);
    sceSdRemote(1, 0x8010, 0x981, 0);
    sceSdRemote(1, 0x8010, 0xA81, 0);
    sceSdRemote(1, 0x80E0, 0, 2, 0, 0);
    sceSdRemote(1, 0x80E0, 1, 2, 0, 0);
    audio->state = MOVIE_AUDIO_STATE_INIT;
    audio->header_count = 0;
    audio->put = 0;
    audio->count = 0;
    audio->total_bytes = 0;
    audio->total_bytes_sent = 0;
    audio->iop_last_pos = 0;
}

int MovieAudio_Delete(MovieAudio *audio) {
    sceSifFreeIopHeap(audio->iop_buffer);

    return 1;
}

void MovieAudio_BeginPut(
        MovieAudio *audio, u8 **first, int *first_size, u8 **second, int *second_size) {
    int free_size;

    if (audio->state == MOVIE_AUDIO_STATE_INIT) {
        *first = audio->header + audio->header_count;
        *first_size = sizeof(audio->header) - audio->header_count;
        *second = audio->data;
        *second_size = audio->size;

        return;
    }

    free_size = audio->size - audio->count;
    if (audio->size - audio->put >= free_size) {
        *first = audio->data + audio->put;
        *first_size = free_size;
        *second = NULL;
        *second_size = 0;
    } else {
        *first = audio->data + audio->put;
        *first_size = audio->size - audio->put;
        *second = audio->data;
        *second_size = free_size - (audio->size - audio->put);
    }
}

void MovieAudio_EndPut(MovieAudio *audio, int size) {
    u32 header_count;
    u32 header_left;
    u32 header_taken;

    if (audio->state == MOVIE_AUDIO_STATE_INIT) {
        header_count = audio->header_count;
        header_left = sizeof(audio->header) - header_count;
        header_taken = (header_left >= (u32)size) ? (u32)size : header_left;
        header_count += header_taken;
        audio->header_count = header_count;
        if (header_count >= sizeof(audio->header)) {
            audio->state = MOVIE_AUDIO_STATE_PRESET;
        }

        size -= header_taken;
    }

    audio->put = (audio->put + size) % audio->size;
    audio->count += size;
    audio->total_bytes += size;
}

s32 MovieAudio_IsPreset(MovieAudio *audio) {
    return audio->total_bytes_sent >= audio->iop_buffer_size;
}

void MovieAudio_Start(MovieAudio *audio) {
    sceSdRemote(1, 0x8010, 0xF80, 0x7FFF);
    sceSdRemote(1, 0x8010, 0x1080, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0x800, 0xC0);
    sceSdRemote(1, 0x8010, 0x801, 0xC);
    sceSdRemote(1, 0x80E0, 0, 0x10, audio->iop_buffer, (audio->iop_buffer_size / 512) * 512);
    audio->state = MOVIE_AUDIO_STATE_PLAY;
}

s32 MovieAudio_SendToIop(MovieAudio *audio) {
    s32 first_dest;
    s32 first_dest_size;
    s32 second_dest;
    s32 second_dest_size;
    s32 sent = 0;
    s32 play_pos;
    s32 aligned;
    s32 get;
    s32 first_size;
    s32 second_size;
    u8 *first_src;

    switch (audio->state) {
    case MOVIE_AUDIO_STATE_INIT:
        return 0;
    case MOVIE_AUDIO_STATE_PRESET:
        first_dest = audio->iop_buffer + audio->total_bytes_sent % audio->iop_buffer_size;
        first_dest_size = audio->iop_buffer_size - audio->total_bytes_sent;
        second_dest = 0;
        second_dest_size = 0;
        break;
    case MOVIE_AUDIO_STATE_PLAY:
        play_pos = (sceSdRemote(1, 0x8100, 0, 0) & 0xFFFFFF) - audio->iop_buffer;
        MovieAudio_GetIopSpace(
                &first_dest, &first_dest_size, &second_dest, &second_dest_size, audio, play_pos);
        break;
    }

    aligned = audio->count / 512 * 512;
    get = (audio->put - audio->count + audio->size) % audio->size;
    first_src = audio->data + get;
    first_size = audio->size - get;
    if (aligned < first_size) {
        first_size = aligned;
    }

    second_size = aligned - first_size;
    if (first_dest_size + second_dest_size >= 512 && first_size + second_size >= 512) {
        sent = MovieAudio_SendTwoAreas(first_dest, first_dest_size, second_dest, second_dest_size,
                first_src, first_size, audio->data, second_size);
    }

    audio->count -= sent;
    audio->total_bytes_sent += sent;
    audio->iop_last_pos = (audio->iop_last_pos + sent) % audio->iop_buffer_size;

    return sent;
}
