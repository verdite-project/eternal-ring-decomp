/* Video elementary-stream PTS/DTS timestamp queue (IsPtsInRegion..viBufGetTs). */
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "game/save.h"

static inline s32 MovieStream_IsInRegionInline(s32 target, s32 pos, s32 len, s32 size) {
    return (target + size - pos) % size < len;
}

s32 MovieStream_IsStampAt(MovieStreamBuffer *stream, s32 stop) {
    s32 size = stream->block_count << 11;
    s32 count = stream->stamp_count;
    s32 write = stream->stamp_write;
    s32 found = 0;
    s32 result = 0;
    s32 i;

    if (count > 0) {
        i = 0;
        do {
            MovieTimeStamp *stamp = &stream->stamps[(write - count + stream->stamp_capacity + i) %
                                                    stream->stamp_capacity];

            if (MovieStream_IsInRegionInline(stop, stamp->pos, stamp->len, size)) {
                found = 1;
                result = 1;
            }

            i++;
        } while (i < count && !found);
    }

    return result;
}

int MovieStream_TrimStamps(MovieStreamBuffer *stream, MovieTimeStamp *new_stamp) {
    MovieTimeStamp *stamp;
    s32 read = (stream->stamp_write - stream->stamp_count + stream->stamp_capacity) %
               stream->stamp_capacity;
    s32 data_size = stream->block_count << 11;
    s32 keep_going = TRUE;

    if (stream->stamp_count > 0) {
        while (keep_going) {
            stamp = stream->stamps + read;
            if (stamp->len == 0 || new_stamp->len == 0) {
                break;
            }

            if (MovieStream_IsStampAt(stream, new_stamp->pos)) {
                if (stamp->pts >= 0) {
                    Movie_DebugPrint("pts is not used(a)\n");
                    stamp->pts = -1;
                    stamp->dts = -1;
                    stamp->pos = 0;
                    stamp->len = 0;
                }

                stream->stamp_count = (stream->stamp_count - 1 >= 0) ? stream->stamp_count - 1 : 0;
            } else if ((stamp->pos + data_size - new_stamp->pos) % data_size < new_stamp->len) {
                s32 overlap = new_stamp->pos + new_stamp->len - stamp->pos;

                stamp->pos = new_stamp->pos + new_stamp->len;
                stamp->len -= overlap;
                if (stamp->len == 0) {
                    if (stamp->pts >= 0) {
                        Movie_DebugPrint("pts is not used(b)\n");
                        stamp->pts = -1;
                        stamp->dts = -1;
                        stamp->pos = 0;
                        stamp->len = 0;
                    }

                    stream->stamp_count =
                            (stream->stamp_count - 1 >= 0) ? stream->stamp_count - 1 : 0;
                }
            } else {
                keep_going = FALSE;
            }

            read = (read + 1) % stream->stamp_capacity;
        }
    }

    return 0;
}

int MovieStream_PutStamp(MovieStreamBuffer *stream, MovieTimeStamp *stamp) {
    int is_queued = FALSE;
    MovieTimeStamp *slot;

    WaitSema(stream->sema);
    if (stream->stamp_count < stream->stamp_capacity) {
        MovieStream_TrimStamps(stream, stamp);
        is_queued = TRUE;
        slot = (MovieTimeStamp *)(stream->stamp_write * sizeof(MovieTimeStamp) +
                                  (int)stream->stamps);
        slot->pos = stamp->pos;
        slot->pts = stamp->pts;
        stream->stamps[stream->stamp_write].len = stamp->len;
        slot->dts = stamp->dts;
        stream->stamp_count++;
        stream->stamp_write = (stream->stamp_write + 1) % stream->stamp_capacity;
    }

    SignalSema(stream->sema);

    return is_queued;
}

s32 MovieStream_GetStamp(MovieStreamBuffer *stream, MovieTimeStamp *stamp_out) {
    u32 madr = *D4_MADR;
    u32 ipu_bp = *IPU_BP;
    s32 bit_pos = stream->saved.ipu_bp & IPU_BP_BIT_POSITION_MASK;
    s32 fifo_qwords = (ipu_bp >> IPU_BP_FP_SHIFT & IPU_BP_FP_MASK) +
                      (ipu_bp >> IPU_BP_IFC_SHIFT & IPU_BP_IFC_MASK);
    s32 size = stream->block_count << 11;
    u32 read_pos = madr - (fifo_qwords << 4);
    s32 found = 0;
    s32 passed = 0;
    s32 stop;
    s32 count;
    s32 write;
    s32 i;

    WaitSema(stream->sema);
    stamp_out->dts = stamp_out->pts = -1;
    stop = (read_pos + (bit_pos >> 3) + size - (uptr)stream->data) % size;
    count = stream->stamp_count;
    write = stream->stamp_write;
    if (count > 0) {
        for (i = 0; i < count && !found; i++) {
            MovieTimeStamp *stamp =
                    &stream->stamps[(write - stream->stamp_count + stream->stamp_capacity + i) %
                                    stream->stamp_capacity];

            if (MovieStream_IsInRegionInline(stop, stamp->pos, stamp->len, size)) {
                found = 1;
                if (stamp->pts >= 0) {
                    stamp_out->pts = stamp->pts;
                    stamp_out->dts = stamp->dts;
                    stamp->dts = stamp->pts = -1;
                }
            } else {
                passed++;
            }
        }

        stream->stamp_count -= stream->stamp_count < passed ? stream->stamp_count : passed;
    }

    SignalSema(stream->sema);

    return 1;
}
