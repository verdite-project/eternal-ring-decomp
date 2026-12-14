/*
 * func_00115408 (0x115408): near 2 of 112.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

void func_00115408(ModelInstance *model, u8 *packet, s32 period, f32 amplitude) {
    sceVu0FVECTOR sq;
    ModelPacketCursor p;
    ModelPacketCursor base;
    ModelVertex *vert;
    ModelVertex *src;
    s32 i;
    s32 strips;
    s32 n;
    s32 phase;
    s32 step;
    s32 tick;

    step = 0x800 / period;
    tick = game_frame_counter % period * step;
    phase = tick % 0x800;
    p.byte = packet;
    base.byte = model->alt_packet_end;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        base.byte += 0x30;
        strips = model->omd_slots[i].strip_count;
        do {
            n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
            p.head++;
            base.head++;
            vert = p.vert;
            src = base.vert;
            do {
                EE_PREFETCH(0, vert + 1);
                n--;
                Vector_MultiplyComponents(sq, vert->pos, vert->pos);
                vert->unk_10[1] = src->unk_10[1] * (sin_cos_table[phase + (s32)((sq[0] + sq[2]) / 180000.0f * 2048.0f)] * amplitude);
                src++;
                vert++;
            } while (n != 0);
            p.vert = vert;
            p.byte += 0x10;
            strips--;
            base.vert = src;
            base.byte += 0x10;
        } while (strips != 0);
    }
}
