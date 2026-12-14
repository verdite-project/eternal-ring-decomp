#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "ee_cache.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

INCLUDE_ASM(func_001150C8);

void func_001152D8(ModelInstance *model, u8 *packet, s32 period, f32 amplitude) {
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

    step = 0x1000 / period;
    tick = game_frame_counter % period * step;
    phase = tick % 0x1000;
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
                vert->unk_20[2] =
                        src->unk_20[2] + sin_cos_table[phase + (n % 3) * 0x200] * amplitude;
                n--;
                src++;
                vert++;
            } while (n != 0);

            p.vert = vert;
            p.byte += 0x10;
            base.vert = src;
            base.byte += 0x10;
            strips--;
        } while (strips != 0);
    }
}

INCLUDE_ASM(func_00115408);
