#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/libvu0.h"

INCLUDE_ASM(func_0011CF80);
INCLUDE_ASM(func_0011D9E0);
INCLUDE_ASM(func_0011E488);

void Collision_MoveActors(void) {
    s32 k;
    ModelHmdHeader *hmd;
    s32 landed_model;
    s32 slot_count;
    s32 prop_count;
    s32 count;
    s32 last;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR push;
    /* Retail copies both direction vectors even though neither is read. */
    Vec4 down = collision_down;
    Vec4 up = collision_up;
    union {
        u8 bytes[128];
        u32 words[32];
    } landed;
    u8 kinds[128];
    u8 skip[128];
    f32 floors[128];
    f32 reach[128];
    ActorCtrl *ctrl;
    ModelInstance *actor;
    ModelInstance *model;
    ActorData *data;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 radius;
    f32 height;
    f32 floor;
    f32 range;
    f32 drop;
    s32 weight;
    s32 actor_count;
    s32 far;
    s32 i;
    s32 n;
    s32 tri;
    u64 excluded_flags;
    u64 model_bits;
    ActorCtrl *next;
    s32 next_index;

    (void)down;
    (void)up;
    count = 0;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    /* Retail calls the clear routine without a prototype here. */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(
            landed.words, sizeof(landed.words) / sizeof(u32));
    ctrl = active_actor_slots;
    /* The separate count check leaves the countdown setup inside the active path. */
    if (actor_count != 0) {
        excluded_flags = 0x60000;
        for (i = actor_count; i != 0; i--, ctrl++) {
            actor = ctrl->actor;
            if (!ctrl->motion.fields.falling) {
                ctrl->motion.fields.reset_flag = 0;
            }

            if (!ctrl->motion.fields.climbing) {
                ctrl->motion.fields.climb_frames = 0;
            }

            ctrl->unk_78 = 0;
            /* The low doubleword contains the model flags in its second halfword. */
            __builtin_memcpy(&model_bits, actor, sizeof(model_bits));
            if (model_bits & excluded_flags) {
                continue;
            }

            if (actor->flags & 0x20) {
                continue;
            }

            if ((ctrl->motion.fields.flags & 2) && (ctrl->motion.fields.flags & 1)) {
                continue;
            }

            floors[count] = 65536.0f;
            collision_actor_list[count] = ctrl;
            reach[count] = actor->radius + actor->radius;
            count++;
        }
    }

    if (count == 0) {
        return;
    }

    ctrl = active_actor_slots;
    i = 0;
    last = count - 1;
    if (actor_count != 0) {
        do {
            next_index = i + 1;
            next = ctrl + 1;
            actor = ctrl->actor;
            data = actor->data;
            if (actor->flags & 4) {
                continue;
            }

            if (actor->flags & 2) {
                continue;
            }

            if (actor->flags & 0x20) {
                continue;
            }

            if (!(data->unk_08 & 4)) {
                continue;
            }

            weight = data->unk_1E6;
            radius = actor->radius;
            height = actor->height;
            for (k = 0; k < actor_count; k++) {
                if (i == k) {
                    if (ctrl->entity_id == 0) {
                        continue;
                    }

                    model = &player_actor_data;
                    COLLISION_RESULT->hit = 0;
                    core_w45_d_cylinder_cylinder(
                            actor->pos, radius, height, model->pos, model->radius, model->height);
                    if (COLLISION_HIT == 0) {
                        continue;
                    }

                    if (actor->pos[1] < model->pos[1] - model->height * 0.8f) {
                        ctrl->floor_height = actor->pos[1] = model->pos[1] - model->height;
                        ctrl->unk_78 |= 0xC;
                    } else if (actor->pos[1] - actor->height * 0.8f < model->pos[1]) {
                        push[0] = actor->pos[0] - COLLISION_POINT(0);
                        push[1] = 0.0f;
                        push[2] = actor->pos[2] - COLLISION_RESULT->point[2];
                        sceVu0Normalize(push, push);
                        Vector_Scale(push, push, radius);
                        actor->pos[0] = COLLISION_POINT(0) + push[0];
                        actor->pos[2] = COLLISION_RESULT->point[2] + push[2];
                        ctrl->unk_78 |= 4;
                    }
                } else {
                    model = active_actor_slots[k].actor;
                    if (model->flags & 4) {
                        continue;
                    }

                    if (model->flags & 2) {
                        continue;
                    }

                    if (model->flags & 0x20) {
                        continue;
                    }

                    COLLISION_RESULT->hit = 0;
                    core_w45_d_cylinder_cylinder(
                            actor->pos, radius, height, model->pos, model->radius, model->height);
                    if (COLLISION_HIT == 0) {
                        continue;
                    }

                    if (actor->pos[1] < model->pos[1] - model->height * 0.8f) {
                        ctrl->unk_78 |= 0xC;
                        ctrl->floor_height = actor->pos[1] = model->pos[1] - model->height;
                    } else if (model->data->unk_1E6 >= weight &&
                               actor->pos[1] - actor->height * 0.8f < COLLISION_POINT(1)) {
                        push[0] = actor->pos[0] - COLLISION_POINT(0);
                        push[1] = 0.0f;
                        push[2] = actor->pos[2] - COLLISION_RESULT->point[2];
                        sceVu0Normalize(push, push);
                        Vector_Scale(push, push, actor->radius);
                        actor->pos[0] = COLLISION_POINT(0) + push[0];
                        actor->pos[2] = COLLISION_RESULT->point[2] + push[2];
                        ctrl->unk_78 |= 4;
                    }
                }
            }
        } while (ctrl = next, i = next_index, i < actor_count);
    }

    model = stage_model_slots;
    for (k = 0; k < slot_count; k++, model++) {
        if (model->flags & 0x20) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }

        range = hmd->radius;
        far = 0;
        i = last;
        do {
            ctrl = collision_actor_list[i];
            actor = ctrl->actor;
            if ((skip[i] = Model_IsBeyondRangeXZ(model, actor->pos, reach[i] + range)) != 0) {
                far++;
            }
        } while (--i != -1);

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

        drop = 80.0f;
        i = last;
        do {
            if (skip[i]) {
                continue;
            }

            ctrl = collision_actor_list[i];
            radius = reach[i];
            floor = floors[i];
            actor = ctrl->actor;
            height = actor->height;
            landed_model = actor->model_index;
            pos[0] = actor->pos[0];
            pos[2] = actor->pos[2];
            p.group = hmd->groups;
            n = hmd->group_count;
            if (!(ACTOR_STATUS_BITS(ctrl) & 0x30000)) {
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[0] == 0xFF) {
                        pos[1] = actor->pos[1];
                        do {
                            Collision_TestCylinderTriangle(entry[0].target, entry[1].target,
                                    entry[2].target, pos, radius, height);
                            if (COLLISION_RESULT->hit != 0) {
                                push[0] = pos[0] - COLLISION_RESULT->point[0];
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                Vector_Copy(ctrl->fly_dir, COLLISION_RESULT->normal);
                                pos[0] = COLLISION_RESULT->point[0] + push[0];
                                pos[2] = COLLISION_RESULT->point[2] + push[2];
                                ctrl->unk_78 |= 1;
                            }

                            tri--;
                            entry++;
                        } while (tri != 0);
                    } else if (entry->color[1] == 0xFF) {
                        pos[1] = actor->pos[1] - drop;
                        do {
                            core_w45_d_drop_onto_triangle(
                                    entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                                floor = COLLISION_POINT(1);
                                landed.bytes[i] = 1;
                                landed_model = k;
                                kinds[i] = entry->color[2];
                                ctrl->unk_78 |= 2;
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
            } else if (ctrl->motion.fields.flags & 2) {
                pos[1] = actor->pos[1];
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[0] == 0xFF) {
                        do {
                            Collision_TestCylinderTriangle(entry[0].target, entry[1].target,
                                    entry[2].target, pos, radius, height);
                            if (COLLISION_RESULT->hit != 0) {
                                push[0] = pos[0] - COLLISION_RESULT->point[0];
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                Vector_Copy(ctrl->fly_dir, COLLISION_RESULT->normal);
                                pos[0] = COLLISION_RESULT->point[0] + push[0];
                                pos[2] = COLLISION_RESULT->point[2] + push[2];
                                ctrl->unk_78 |= 1;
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
            } else {
                pos[1] = actor->pos[1] - drop;
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[1] == 0xFF) {
                        do {
                            core_w45_d_drop_onto_triangle(
                                    entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0) {
                                if (COLLISION_POINT(1) < floor) {
                                    floor = COLLISION_POINT(1);
                                }

                                landed.bytes[i] = 1;
                                landed_model = k;
                                kinds[i] = entry->color[2];
                                ctrl->unk_78 |= 2;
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
            }

            actor->pos[0] = pos[0];
            actor->pos[2] = pos[2];
            if (actor->model_index != 0xFFFF) {
                actor->model_index = landed_model;
            }

            floors[i] = floor;
        } while (--i != -1);
    }

    model = stage_prop_model_slots;
    for (k = 0; k < prop_count; k++, model++) {
        if (model->flags & 2) {
            continue;
        }

        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }

        range = hmd->radius;
        far = 0;
        i = last;
        do {
            ctrl = collision_actor_list[i];
            actor = ctrl->actor;
            if ((skip[i] = Model_IsBeyondRangeXZ(model, actor->pos, reach[i] + range)) != 0) {
                far++;
            }
        } while (--i != -1);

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

        drop = 80.0f;
        i = last;
        do {
            if (skip[i]) {
                continue;
            }

            ctrl = collision_actor_list[i];
            radius = reach[i];
            floor = floors[i];
            actor = ctrl->actor;
            height = actor->height;
            pos[0] = actor->pos[0];
            pos[2] = actor->pos[2];
            p.group = hmd->groups;
            n = hmd->group_count;
            if (!(ACTOR_STATUS_BITS(ctrl) & 0x30000)) {
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[0] == 0xFF) {
                        pos[1] = actor->pos[1];
                        do {
                            Collision_TestCylinderTriangle(entry[0].target, entry[1].target,
                                    entry[2].target, pos, radius, height);
                            if (COLLISION_RESULT->hit != 0) {
                                push[0] = pos[0] - COLLISION_RESULT->point[0];
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                Vector_Copy(ctrl->fly_dir, COLLISION_RESULT->normal);
                                pos[0] = COLLISION_RESULT->point[0] + push[0];
                                pos[2] = COLLISION_RESULT->point[2] + push[2];
                                ctrl->unk_78 |= 1;
                            }

                            tri--;
                            entry++;
                        } while (tri != 0);
                    } else if (entry->color[1] == 0xFF) {
                        pos[1] = actor->pos[1] - drop;
                        do {
                            core_w45_d_drop_onto_triangle(
                                    entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                                floor = COLLISION_POINT(1);
                                landed.bytes[i] = 1;
                                kinds[i] = entry->color[2];
                                ctrl->unk_78 |= 2;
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
            } else if (ctrl->motion.fields.flags & 2) {
                pos[1] = actor->pos[1];
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[0] == 0xFF) {
                        do {
                            Collision_TestCylinderTriangle(entry[0].target, entry[1].target,
                                    entry[2].target, pos, radius, height);
                            if (COLLISION_RESULT->hit != 0) {
                                push[0] = pos[0] - COLLISION_RESULT->point[0];
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                Vector_Copy(ctrl->fly_dir, COLLISION_RESULT->normal);
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                pos[0] = COLLISION_RESULT->point[0] + push[0];
                                pos[2] = COLLISION_RESULT->point[2] + push[2];
                                ctrl->unk_78 |= 1;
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
            } else {
                pos[1] = actor->pos[1] - drop;
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[1] == 0xFF) {
                        do {
                            core_w45_d_drop_onto_triangle(
                                    entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                                floor = COLLISION_POINT(1);
                                landed.bytes[i] = 1;
                                kinds[i] = entry->color[2];
                                ctrl->unk_78 |= 2;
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
            }

            actor->pos[0] = pos[0];
            actor->pos[2] = pos[2];
            floors[i] = floor;
        } while (--i != -1);
    }

    i = last;
    do {
        ctrl = collision_actor_list[i];
        actor = ctrl->actor;
        if (landed.bytes[i]) {
            switch (kinds[i]) {
            case 1:
                if (!(ctrl->motion.fields.flags & 8) &&
                        -50.0f < actor->pos[1] - ctrl->floor_height) {
                    ctrl->health = 0;
                    actor->unk_15A = 1;
                }

                break;
            case 2:
                if (!(ctrl->motion.fields.flags & 8) &&
                        -50.0f < actor->pos[1] - ctrl->floor_height) {
                    ctrl->health = 0;
                    actor->unk_15A = 2;
                }

                break;
            }

            if (actor->unk_15A != 1) {
                if (actor->pos[1] < floors[i]) {
                    ctrl->motion.fields.climbing = 0;
                    ctrl->motion.fields.climb_frames = 0;
                    if (!(ctrl->unk_78 & 8)) {
                        ctrl->floor_height = floors[i];
                        if (!(ctrl->motion.fields.flags & 8)) {
                            Actor_FallToFloor(ctrl);
                        }
                    }
                } else if (floors[i] < actor->pos[1]) {
                    ctrl->motion.fields.falling = 0;
                    ctrl->motion.fields.reset_flag = 0;
                    ctrl->floor_height = floors[i];
                    Actor_ClimbToFloor(ctrl);
                } else {
                    ctrl->motion.fields.climbing = 0;
                    ctrl->motion.fields.falling = 0;
                    ctrl->motion.fields.climb_frames = 0;
                    ctrl->motion.fields.reset_flag = 0;
                }
            }
        }

        if (actor->unk_15A == 1) {
            ctrl->floor_height = 65536.0f;
            Actor_FallToFloor(ctrl);
        }
    } while (--i != -1);
}

void Actor_FallToFloor(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 step;

    actor = ctrl->actor;
    ctrl->motion.fields.falling = 1;
    if (actor->pos[1] < ctrl->floor_height) {
        step = (f32)(ctrl->motion.fields.reset_flag * ctrl->motion.fields.reset_flag);
        step *= 0.0625f;
        if (step < 4.0f) {
            step = 4.0f;
        }

        if (32.0f < step) {
            step = 32.0f;
        }

        actor->pos[1] += step;
        step = ctrl->floor_height - actor->pos[1];
        if (step < 0.0002f) {
            actor->pos[1] = ctrl->floor_height;
            ctrl->motion.fields.falling = 0;
            ctrl->motion.fields.reset_flag = 0;
        }
    }

    ctrl->motion.fields.reset_flag++;
}

void Actor_ClimbToFloor(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 step;

    actor = ctrl->actor;
    ctrl->motion.fields.climbing = 1;
    if (ctrl->floor_height < actor->pos[1]) {
        step = (f32)(ctrl->motion.fields.climb_frames * ctrl->motion.fields.climb_frames);
        step *= 0.125f;
        step += 1.0f;
        if (8.0f < step) {
            step = 8.0f;
        }

        actor->pos[1] -= step;
        step = actor->pos[1] - ctrl->floor_height;
        if (step < 0.0002f) {
            actor->pos[1] = ctrl->floor_height;
        }
    }

    ctrl->motion.fields.climb_frames++;
}
