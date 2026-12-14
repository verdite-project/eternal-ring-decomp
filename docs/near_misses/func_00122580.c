/*
 * func_00122580 (0x122580): near 129 of 258 (103 after aligning; the draft is 251 long).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_00121438.headers.diff.
 */
#include "ee_cache.h"
#include "game/math.h"

extern sceVu0FMATRIX D_001F5800;

void func_00122580(void) {
    sceVu0FVECTOR pos;
    sceVu0FMATRIX matrix;
    u8 landed[0x200];
    u8 skip[0x200];
    f32 floor[0x200];
    ModelInstance *model;
    ModelInstance *prop;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 *out;
    u8 *flag;
    f32 radius;
    f32 lowest;
    s32 prop_count;
    s32 i;
    s32 slot_count;
    s32 far;
    s32 j;
    s32 n;
    s32 tri;

    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    Memory_ZeroWords(landed, 0x80);
    out = floor;
    for (j = prop_count; j != 0; j--) {
        *out = 65536.0f;
        out++;
    }
    model = stage_model_slots;
    for (i = 0; i < slot_count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }
        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }
        far = 0;
        radius = hmd->radius;
        prop = stage_prop_model_slots;
        flag = skip;
        for (j = prop_count; j != 0; j--, prop++) {
            *flag = 0;
            if ((model->info->unk_34 & 1) != (prop->info->unk_34 & 1)) {
                *flag = 1;
                far++;
            } else if (Model_IsBeyondRangeXZ(model, prop->pos,
                               ((ModelHmdHeader *)prop->hmd_data)->radius + radius) != 0) {
                *flag = 1;
                far++;
            }
            flag++;
        }
        if (far == prop_count) {
            continue;
        }
        Matrix_Multiply(matrix, model->world_mat, D_001F5800);
        Vu0_LoadMatrix(matrix);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        do {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        } while (n != 0);
        n = hmd->vert_count % 3;
        prop = stage_prop_model_slots;
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }
        j = 0;
        if (j >= prop_count) {
            continue;
        }
    next_prop:
        if (skip[j] == 0) {
            lowest = floor[j];
            pos[0] = prop->pos[0];
            pos[1] = prop->pos[1] - 80.0f;
            pos[2] = prop->pos[2];
            n = hmd->group_count;
            p.group = hmd->groups;
            do {
                entry = p.group->entries;
                tri = p.group->entry_count - 2;
                if (entry->color[1] == 0xFF) {
                    do {
                        core_w45_d_drop_onto_triangle(
                                entry[0].target, entry[1].target, entry[2].target, pos);
                        if (COLLISION_HIT != 0) {
                            if (COLLISION_POINT(1) < lowest) {
                                lowest = COLLISION_POINT(1);
                                prop->model_index = i;
                            }
                            landed[j] = 1;
                        }
                        tri--;
                        entry++;
                    } while (tri != 0);
                } else {
                    entry += tri;
                }
                p.entry = entry + 2;
                n--;
            } while (n != 0);
            floor[j] = lowest;
        }
        prop++;
        if (++j < prop_count) {
            goto next_prop;
        }
    }
}
