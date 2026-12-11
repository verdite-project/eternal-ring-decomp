/*
 * func_001150C8 (0x1150C8): near 2 of 131.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"

void func_001150C8(ModelInstance *model, u8 *packet, f32 *light, Vec4 *color) {
    sceVu0FVECTOR local_light;
    sceVu0FVECTOR delta;
    sceVu0FVECTOR add;
    sceVu0FVECTOR unused;
    sceVu0FMATRIX inverse;
    ModelPacketCursor p;
    ModelPacketCursor base;
    ModelVertex *vert;
    s32 i;
    s32 strips;
    s32 n;
    f32 radius_sq;
    f32 inv_radius_sq;
    f32 dist_sq;

    memset(unused, 0, sizeof(unused));
    radius_sq = light[3] * light[3];
    light[3] = 1.0f;
    inv_radius_sq = 1.0f / radius_sq;
    p.byte = packet;
    base.byte = model->alt_packet_end;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        base.byte += 0x30;
        sceVu0InversMatrix(inverse, model->bones[i].mat);
        Vector_ApplyMatrix(local_light, inverse, light);
        strips = model->omd_slots[i].strip_count;
        do {
            n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
            p.head++;
            base.head++;
            vert = p.vert;
            do {
                Vector_Subtract(delta, vert->pos, local_light);
                dist_sq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
                if (radius_sq < dist_sq) {
                    Vector_Copy(vert->color, base.vert->color);
                } else {
                    Vector_Scale(add, color, 1.0f - dist_sq * inv_radius_sq);
                    Vector_Add(vert->color, base.vert->color, add);
                }
                base.vert++;
                n--;
                vert++;
            } while (n != 0);
            p.vert = vert;
            p.byte += 0x10;
            strips--;
            base.byte += 0x10;
        } while (strips != 0);
    }
}

INCLUDE_ASM(func_001152D8);
INCLUDE_ASM(func_00115408);
