/* Video elementary-stream DMA ring buffer and PTS/DTS timestamp queue (viBufCreate..viBufGetTs). */
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/save.h"

#define IS_IN_REGION(index, start, count, size) \
    (((index) + (size) - (start)) % (size) >= 0 && ((index) + (size) - (start)) % (size) < (count))

int MovieStream_GetBlockIndex(MovieStreamBuffer *stream, u32 address) {
    if (address == ((u32)(stream->block_count * sizeof(MovieDmaTag) + (u32)stream->tags +
                            sizeof(MovieDmaTag)) &
                           EE_PHYSICAL_ADDRESS_MASK)) {
        return 0;
    }

    return (address - (u32)stream->data) / 0x800;
}

void Movie_SetD3Chcr(int chcr) {
    *D_ENABLEW = *D_ENABLER | D_ENABLE_HOLD;
    *D3_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & ~D_ENABLE_HOLD;
}

void Movie_SetD4Chcr(int chcr) {
    *D_ENABLEW = *D_ENABLER | D_ENABLE_HOLD;
    *D4_CHCR = chcr;
    *D_ENABLEW = *D_ENABLER & ~D_ENABLE_HOLD;
}

void Movie_SetDmaTag(MovieDmaTag *dma_tag, u32 address, u32 tag_id, u32 qwc) {
    dma_tag->tag = ((u64)address << 32) | ((u64)tag_id << 28) | (u64)qwc;
}

int MovieStream_Init(MovieStreamBuffer *stream, u8 *data, MovieDmaTag *tags, int block_count,
        MovieTimeStamp *stamps, int stamp_capacity) {
    struct SemaParam sema_param;
    int i;

    stream->data = data;
    stream->tags = (MovieDmaTag *)(((u32)tags & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS);
    stream->block_count = block_count;
    stream->data_size = block_count * 0x800;
    stream->dma_start = 0;
    stream->dma_count = 0;
    stream->read_bytes = 0;
    stream->is_active = TRUE;
    stream->total_bytes = 0;
    stream->stamps = stamps;
    stream->stamp_capacity = stamp_capacity;
    stream->stamp_count = 0;
    stream->stamp_write = 0;
    for (i = 0; i < stamp_capacity; i++) {
        stamps[i].pts = -1;
        stamps[i].dts = -1;
        stamps[i].pos = 0;
        stamps[i].len = 0;
    }

    sema_param.initCount = 1;
    sema_param.maxCount = 1;
    stream->sema = CreateSema(&sema_param);
    for (i = 0; i < stream->block_count; i++) {
        Movie_SetDmaTag(&tags[i], (u32)(data + i * 0x800), 3, 0x80);
    }

    Movie_SetDmaTag(&tags[i], (u32)tags & EE_PHYSICAL_ADDRESS_MASK, 2, 0);
    *D4_MADR = (u32)stream->data & EE_PHYSICAL_ADDRESS_MASK;
    *D4_TADR = (u32)stream->tags & EE_PHYSICAL_ADDRESS_MASK;
    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);

    return TRUE;
}

int MovieStream_Reset(MovieStreamBuffer *stream) {
    int i;

    stream->is_active = TRUE;
    stream->dma_start = 0;
    stream->dma_count = 0;
    stream->read_bytes = 0;
    stream->total_bytes = 0;
    stream->saved.d4_madr = 0;
    stream->saved.d4_tadr = 0;
    stream->saved.d4_qwc = 0;
    stream->saved.d4_chcr = 0;
    for (i = 0; i < stream->block_count; i++) {
        Movie_SetDmaTag(stream->tags + i, (u32)(stream->data + i * 0x800), 3, 0x80);
    }

    Movie_SetDmaTag(stream->tags + i, (u32)stream->tags & EE_PHYSICAL_ADDRESS_MASK, 2, 0);
    *D4_MADR = (u32)stream->data & EE_PHYSICAL_ADDRESS_MASK;
    *D4_TADR = (u32)stream->tags & EE_PHYSICAL_ADDRESS_MASK;
    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);

    return TRUE;
}

void MovieStream_BeginPut(
        MovieStreamBuffer *stream, u8 **first, int *first_size, u8 **second, int *second_size) {
    int write_pos;
    int until_end;
    int free_size;
    int reserved;

    WaitSema(stream->sema);
    reserved = stream->dma_count + 2;
    free_size = (stream->block_count - reserved) * 0x800 - stream->read_bytes;
    write_pos = ((stream->dma_start + stream->dma_count) * 0x800 + stream->read_bytes) %
                stream->data_size;
    until_end = stream->data_size - write_pos;
    if (until_end >= free_size) {
        *first = (u8 *)(MOVIE_STREAM_DATA_ADDRESS(stream) + write_pos);
        *first_size = free_size;
        *second = NULL;
        *second_size = 0;
    } else {
        *first_size = until_end;
        *first = (u8 *)(MOVIE_STREAM_DATA_ADDRESS(stream) + write_pos);
        *second = (u8 *)MOVIE_STREAM_DATA_ADDRESS(stream);
        *second_size = free_size - (stream->data_size - write_pos);
    }

    SignalSema(stream->sema);
}

void MovieStream_EndPut(MovieStreamBuffer *stream, int size) {
    WaitSema(stream->sema);
    stream->read_bytes += size;
    stream->total_bytes = size + stream->total_bytes;
    SignalSema(stream->sema);
}

s32 MovieStream_AddDma(MovieStreamBuffer *stream) {
    s32 i;
    s32 consumed;
    s32 read_count;
    s32 index;
    s32 added = FALSE;
    u32 d4_chcr;
    s32 read_start;
    s32 pos;

    WaitSema(stream->sema);
    if (!stream->is_active) {
        Movie_DebugPrint("DMA ADD not active\n");

        return FALSE;
    }

    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);
    d4_chcr = *D4_CHCR;
    index = MovieStream_GetBlockIndex(stream, *D4_MADR);
    consumed = (index + stream->block_count - stream->dma_start) % stream->block_count;
    stream->dma_start = (stream->dma_start + consumed) % stream->block_count;
    stream->dma_count -= consumed;
    read_start = (stream->dma_start + stream->dma_count) % stream->block_count;
    read_count = stream->read_bytes / 0x800;
    stream->read_bytes -= read_count * 0x800;
    if (read_count > 0) {
        s32 last = (stream->dma_start + stream->dma_count - 1 + stream->block_count) %
                   stream->block_count;

        Movie_SetDmaTag(stream->tags + last, (u32)(stream->data + last * 0x800), 3, 0x80);
        added = TRUE;
    }

    pos = read_start;
    for (i = 0; i < read_count; i++) {
        s32 tag_id = (i == read_count - 1) ? 0 : 3;

        Movie_SetDmaTag(stream->tags + pos, (u32)(stream->data + pos * 0x800), tag_id, 0x80);
        pos = (pos + 1) % stream->block_count;
    }

    stream->dma_count += read_count;
    if (stream->dma_count != 0) {
        if (added) {
            d4_chcr = (d4_chcr & ~D_CHCR_TAG_ID_BITS) | DMA_TAG_ID_REF;
        }

        Movie_SetD4Chcr(d4_chcr | D_CHCR_STR);
    }

    SignalSema(stream->sema);

    return TRUE;
}
