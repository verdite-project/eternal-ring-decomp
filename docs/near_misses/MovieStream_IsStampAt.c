/*
 * MovieStream_IsStampAt (0x1C8120): near 16 of 39.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
/* Video elementary-stream DMA ring buffer control (viBufDelete..viBufFlush). */
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"

int MovieStream_Delete(MovieStreamBuffer *stream) {
    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema(stream->sema);

    return 1;
}

int MovieStream_IsActive(MovieStreamBuffer *stream) {
    s32 is_active;

    WaitSema(stream->sema);
    is_active = stream->is_active;
    SignalSema(stream->sema);

    return is_active;
}

int MovieStream_GetCount(MovieStreamBuffer *stream) {
    int count;

    WaitSema(stream->sema);
    count = (stream->dma_count << 11) + stream->read_bytes;
    SignalSema(stream->sema);

    return count;
}

void MovieStream_Flush(MovieStreamBuffer *stream) {
    WaitSema(stream->sema);
    stream->read_bytes = (stream->read_bytes + 0x7FF) / 0x800 * 0x800;
    SignalSema(stream->sema);
}

static inline int MovieStream_IsInRegionInline(int target, int pos, int len, int size) {
    return (target + size - pos) % size < len;
}

int MovieStream_IsStampAt(MovieStreamBuffer *stream, s32 stop) {
    s32 size = stream->block_count << 11;
    s32 count = stream->stamp_count;
    s32 found = 0;
    s32 result = 0;
    s32 i;

    for (i = 0; i < count && !found; i++) {
        MovieTimeStamp *stamp = &stream->stamps[(stream->stamp_write - count + stream->stamp_capacity + i) %
                stream->stamp_capacity];

        if (MovieStream_IsInRegionInline(stop, stamp->pos, stamp->len, size)) {
            found = 1;
            result = 1;
        }
    }
    return result;
}
