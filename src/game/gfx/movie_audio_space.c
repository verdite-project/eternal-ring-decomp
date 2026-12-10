/* SPU2 IOP audio play-cursor free-space helper (getAreaIOP). */
#include "gfx/movie.h"
#include "game/gfx.h"

void MovieAudio_GetIopSpace(int *first, int *first_size, int *second, int *second_size,
        MovieAudio *audio, int play_pos) {
    int buffer_size = audio->iop_buffer_size;
    int last_pos = audio->iop_last_pos;
    int free_size;

    free_size = (((play_pos + buffer_size) - last_pos) - 0x200) % buffer_size;
    free_size = (free_size / 512) * 512;
    if ((buffer_size - last_pos) >= free_size) {
        *first = audio->iop_buffer + audio->iop_last_pos;
        *first_size = free_size;
        *second = 0;
        *second_size = 0;

        return;
    }

    *first = audio->iop_buffer + audio->iop_last_pos;
    *first_size = audio->iop_buffer_size - audio->iop_last_pos;
    *second = audio->iop_buffer;
    *second_size = free_size - (audio->iop_buffer_size - audio->iop_last_pos);
}

s32 MovieAudio_SendTwoAreas(s32 first_dest, s32 first_dest_size, s32 second_dest,
        s32 second_dest_size, u8 *first_src, s32 first_src_size, u8 *second_src,
        s32 second_src_size) {
    if (first_dest_size + second_dest_size < first_src_size + second_src_size) {
        s32 excess = (first_src_size + second_src_size) - (first_dest_size + second_dest_size);

        if (excess >= second_src_size) {
            first_src_size -= excess - second_src_size;
            second_src_size = 0;
        } else {
            second_src_size -= excess;
        }
    }

    if (first_src_size >= first_dest_size) {
        Movie_SendToIop(first_dest, first_src, first_dest_size);
        Movie_SendToIop(second_dest, first_src + first_dest_size, first_src_size - first_dest_size);
        Movie_SendToIop(
                second_dest + first_src_size - first_dest_size, second_src, second_src_size);
    } else if (second_src_size >= first_dest_size - first_src_size) {
        Movie_SendToIop(first_dest, first_src, first_src_size);
        Movie_SendToIop(first_dest + first_src_size, second_src, first_dest_size - first_src_size);
        Movie_SendToIop(second_dest, second_src + first_dest_size - first_src_size,
                second_src_size - (first_dest_size - first_src_size));
    } else {
        Movie_SendToIop(first_dest, first_src, first_src_size);
        Movie_SendToIop(first_dest + first_src_size, second_src, second_src_size);
    }

    return first_src_size + second_src_size;
}
