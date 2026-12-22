#include "common.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "ee_cache.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

void Model_ApplyPointLight(ModelInstance *model, u8 *packet, f32 *light, Vec4 *color) {
    sceVu0FVECTOR local_light;
    sceVu0FVECTOR delta;
    sceVu0FVECTOR add;
    sceVu0FVECTOR unused; /* Retail clears a fourth vector that it never reads. */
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
        p.byte += 3 * sizeof(Uint128);
        base.byte += 3 * sizeof(Uint128);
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
                    base.vert++;
                    vert++;
                } else {
                    Vector_Scale(add, color, 1.0f - dist_sq * inv_radius_sq);
                    Vector_Add(vert->color, base.vert->color, add);
                    base.vert++;
                    vert++;
                }

                n--;
            } while (n != 0);

            p.vert = vert;
            p.byte += sizeof(Uint128);
            strips--;
            base.byte += sizeof(Uint128);
        } while (strips != 0);
    }
}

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

void func_00115408(ModelInstance *model, u8 *packet, f32 amplitude, s32 period) {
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
    s32 angle;

    step = 0x800 / period;
    angle = game_frame_counter % period * step;
    phase = angle % 0x800;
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
                angle = (sq[0] + sq[2]) / 180000.0f * 2048.0f;
                vert->unk_10[1] = src->unk_10[1] * (sin_cos_table[phase + angle] * amplitude);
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
