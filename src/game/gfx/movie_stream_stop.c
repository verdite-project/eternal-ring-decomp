/* Video elementary-stream DMA halt, state save and resume (viBufStopDMA, viBufRestartDMA). */
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"

int MovieStream_StopDma(MovieStreamBuffer *stream) {
    WaitSema(stream->sema);
    stream->is_active = FALSE;
    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);
    stream->saved.d4_madr = *D4_MADR;
    stream->saved.d4_tadr = *D4_TADR;
    stream->saved.d4_qwc = *D4_QWC;
    stream->saved.d4_chcr = *D4_CHCR;
    while (*IPU_CTRL & IPU_CTRL_OFC_MASK) {
    }

    Movie_SetD3Chcr(0);
    stream->saved.d3_madr = *D3_MADR;
    stream->saved.d3_qwc = *D3_QWC;
    stream->saved.d3_chcr = *D3_CHCR;
    stream->saved.ipu_bp = *IPU_BP;
    stream->saved.ipu_ctrl = *IPU_CTRL;
    SignalSema(stream->sema);

    return TRUE;
}

#define IS_IN_REGION(index, start, count, size) \
    (((index) + (size) - (start)) % (size) >= 0 && ((index) + (size) - (start)) % (size) < (count))

s32 MovieStream_RestartDma(MovieStreamBuffer *stream) {
    s32 bp = stream->saved.ipu_bp & 0x7F;
    s32 fifo = ((stream->saved.ipu_bp >> 16) & 0x3) + ((stream->saved.ipu_bp >> 8) & 0xF);
    u32 d4_madr = stream->saved.d4_madr - fifo * 16;
    u32 d4_qwc = stream->saved.d4_qwc + fifo;
    u32 d4_tadr = stream->saved.d4_tadr;
    u32 d4_chcr = stream->saved.d4_chcr | D_CHCR_STR;

    WaitSema(stream->sema);
    if (d4_madr < (u32)stream->data) {
        s32 tag_id;

        d4_qwc = ((u32)stream->data - d4_madr) >> 4;
        d4_madr += stream->block_count * 0x800;
        d4_tadr = (u32)stream->tags & EE_PHYSICAL_ADDRESS_MASK;
        tag_id = (stream->saved.d4_madr == (u32)stream->data ||
                         stream->saved.d4_madr == (u32)stream->data + stream->block_count * 0x800)
                         ? 0
                         : 3;
        d4_chcr = (stream->saved.d4_chcr & ~D_CHCR_TAG_ID_BITS) | (tag_id << 28) | D_CHCR_STR;
        if (!IS_IN_REGION(0, stream->dma_start, stream->dma_count, stream->block_count)) {
            stream->dma_start = stream->block_count - 1;
            stream->dma_count++;
        }
    } else {
        s32 index = MovieStream_GetBlockIndex(stream, stream->saved.d4_madr);
        s32 next = MovieStream_GetBlockIndex(stream, d4_madr);

        if (index != next) {
            s32 tag_id;
            u32 stop_madr;
            u32 write_madr;

            stop_madr = (u32)stream->data + (stream->saved.d4_madr - (u32)stream->data) %
                                                    (u32)(stream->block_count * 0x800);
            write_madr = (u32)stream->data +
                         ((stream->dma_start + stream->dma_count) % stream->block_count) * 0x800;
            d4_tadr = (index * sizeof(MovieDmaTag) + (u32)stream->tags) & EE_PHYSICAL_ADDRESS_MASK;
            d4_qwc = ((u32)stream->data + index * 0x800 - d4_madr) >> 4;
            tag_id = (stop_madr == write_madr) ? 0 : 3;
            d4_chcr = (stream->saved.d4_chcr & ~D_CHCR_TAG_ID_BITS) | (tag_id << 28) | D_CHCR_STR;
            if (!IS_IN_REGION(next, stream->dma_start, stream->dma_count, stream->block_count)) {
                stream->dma_start = next;
                stream->dma_count++;
            }
        }
    }

    if (stream->saved.d3_madr != 0 && stream->saved.d3_qwc != 0) {
        *D3_MADR = stream->saved.d3_madr;
        *D3_QWC = stream->saved.d3_qwc;
        Movie_SetD3Chcr(stream->saved.d3_chcr | D_CHCR_STR);
    }

    if (stream->dma_count != 0) {
        while (*IPU_CTRL < 0) {
        }

        *IPU_CMD = bp;
        while (*IPU_CTRL < 0) {
        }
    }

    *D4_MADR = d4_madr;
    *D4_TADR = d4_tadr;
    *D4_QWC = d4_qwc;
    if (stream->dma_count != 0) {
        Movie_SetD4Chcr(d4_chcr);
    }

    *IPU_CTRL = stream->saved.ipu_ctrl;
    stream->is_active = TRUE;
    SignalSema(stream->sema);

    return TRUE;
}
