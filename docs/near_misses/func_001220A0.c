/*
 * func_001220A0 (0x1220A0): near 238 of 312 (148 after aligning; the draft is 306 long).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_00121438.headers.diff.
 */
#include "ee_cache.h"
#include "game/math.h"

extern ActorCtrl *D_01ADDE60[];

void func_001220A0(void) {
    sceVu0FVECTOR pos;
    sceVu0FVECTOR unused;
    sceVu0FVECTOR down = {0.0f, -1.0f, 0.0f, 1.0f};
    sceVu0FVECTOR up = {0.0f, 1.0f, 0.0f, 1.0f};
    u8 landed[0x100];
    u8 skip[0x100];
    f32 floor[0x100];
    ModelInstance *model;
    ModelInstance *actor;
    ActorCtrl *ctrl;
    ActorCtrl **list;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 *out;
    u8 *flag;
    f32 radius;
    f32 lowest;
    s32 slot_count;
    s32 actor_count;
    s32 count;
    s32 far;
    s32 i;
    s32 j;
    s32 n;
    s32 tri;

    (void)down;
    (void)up;
    count = 0;
    slot_count = stage_control->slot_count;
    actor_count = stage_control->active_slots;
    Memory_ZeroWords(landed, 0x40);
    ctrl = active_actor_slots;
    if (actor_count != 0) {
        out = floor;
        list = D_01ADDE60;
        for (j = actor_count; j != 0; j--) {
            *out = 65536.0f;
            count++;
            ctrl->unk_78 = 0;
            out++;
            *list = ctrl;
            list++;
            ctrl++;
        }
    }
    if (count == 0) {
        return;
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
        flag = skip;
        list = D_01ADDE60;
        for (j = 0; j < count; j++) {
            actor = (*list)->actor;
            *flag = 0;
            if ((model->info->unk_34 & 1) != (actor->info->unk_34 & 1)) {
                *flag = 1;
                far++;
            } else if (Model_IsBeyondRangeXZ(model, actor->pos, actor->radius + radius) != 0) {
                *flag = 1;
                far++;
            }
            flag++;
            list++;
        }
        if (far == count) {
            continue;
        }
        Vu0_LoadMatrix(model->world_mat);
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
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }
        j = 0;
        goto drop_test;
        do {
            if (skip[j] == 0) {
                actor = D_01ADDE60[j]->actor;
                lowest = floor[j];
                pos[0] = actor->pos[0];
                pos[1] = actor->pos[1] - 80.0f;
                pos[2] = actor->pos[2];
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
                                    actor->model_index = i;
                                    lowest = COLLISION_POINT(1);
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
            j++;
        drop_test:;
        } while (j < count);
    }
    ctrl = active_actor_slots;
    out = floor;
    for (j = 0; j < actor_count; j++, ctrl++, out++) {
        actor = ctrl->actor;
        if (landed[j] != 0) {
            ctrl->floor_height = *out;
        } else {
            ctrl->floor_height = actor->pos[1];
            actor->model_index = 0xFFFF;
        }
    }

}
