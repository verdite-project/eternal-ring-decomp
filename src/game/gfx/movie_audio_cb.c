/* The MPEG demux callbacks of the movie player (video and PCM audio) and their ring copy. */
#include "gfx/movie.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "game/save.h"

static s32 Movie_CopyTwoAreas(u8 *first_dest, s32 first_dest_size, u8 *second_dest,
        s32 second_dest_size, u8 *first_src, s32 first_src_size, u8 *second_src,
        s32 second_src_size);

s32 Movie_VideoCallback(sceMpeg *mpeg, void *callback_data, void *user_data) {
    MovieStreamCallbackData *stream_data = callback_data;
    MovieReadBuffer *read_buffer = user_data;
    u8 *first_dest;
    s32 first_dest_size;
    u8 *second_dest;
    s32 second_dest_size;
    u8 *src = stream_data->data;
    u32 len = stream_data->len;
    u32 first_src_size = read_buffer->data + read_buffer->size - src;
    u32 second_src_size;
    s32 copied;

    (void)mpeg;
    if (len < first_src_size) {
        first_src_size = len;
    }

    second_src_size = len - first_src_size;
    MovieVideo_BeginPut(
            &movie_decoder, &first_dest, &first_dest_size, &second_dest, &second_dest_size);
    copied = Movie_CopyTwoAreas(EE_UNCACHED_PTR(first_dest), first_dest_size,
            EE_UNCACHED_PTR(second_dest), second_dest_size, src, first_src_size, read_buffer->data,
            second_src_size);
    if (copied > 0 && MovieVideo_PutStamp(&movie_decoder, stream_data->pts, stream_data->dts,
                              first_dest, copied) == 0) {
        Movie_DebugPrint("pts buffer overflow\n");
    }

    MovieVideo_EndPut(&movie_decoder, copied);

    return copied > 0;
}

s32 Movie_AudioCallback(sceMpeg *mpeg, void *callback_data, void *user_data) {
    MovieStreamCallbackData *stream_data = callback_data;
    MovieReadBuffer *read_buffer = user_data;
    u8 *first_dest;
    int first_dest_size;
    u8 *second_dest;
    int second_dest_size;
    u8 *first_src;
    int second_src_size;
    int remaining;
    int first_src_size;
    u8 *end;
    int ring_size;
    int copied;

    (void)mpeg;
    ring_size = read_buffer->size;
    remaining = stream_data->len - 4;
    end = read_buffer->data + ring_size;
    first_src = stream_data->data + 4;
    if (first_src >= end) {
        first_src -= ring_size;
    }

    first_src_size = end - first_src;
    first_src_size = (remaining < first_src_size) ? remaining : first_src_size;
    second_src_size = remaining - first_src_size;
    MovieAudio_BeginPut(
            &movie_audio, &first_dest, &first_dest_size, &second_dest, &second_dest_size);
    copied = Movie_CopyTwoAreas(first_dest, first_dest_size, second_dest, second_dest_size,
            first_src, first_src_size, read_buffer->data, second_src_size);
    MovieAudio_EndPut(&movie_audio, copied);

    return copied > 0;
}

static s32 Movie_CopyTwoAreas(u8 *first_dest, s32 first_dest_size, u8 *second_dest,
        s32 second_dest_size, u8 *first_src, s32 first_src_size, u8 *second_src,
        s32 second_src_size) {
    if (first_dest_size + second_dest_size < first_src_size + second_src_size) {
        return 0;
    }

    if (first_src_size >= first_dest_size) {
        memcpy(first_dest, first_src, first_dest_size);
        memcpy(second_dest, first_src + first_dest_size, first_src_size - first_dest_size);
        memcpy(second_dest + first_src_size - first_dest_size, second_src, second_src_size);
    } else if (second_src_size >= first_dest_size - first_src_size) {
        memcpy(first_dest, first_src, first_src_size);
        memcpy(first_dest + first_src_size, second_src, first_dest_size - first_src_size);
        memcpy(second_dest, second_src + first_dest_size - first_src_size,
                second_src_size - (first_dest_size - first_src_size));
    } else {
        memcpy(first_dest, first_src, first_src_size);
        memcpy(first_dest + first_src_size, second_src, second_src_size);
    }

    return first_src_size + second_src_size;
}
