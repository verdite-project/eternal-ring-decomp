/*
 * func_0011E488 (0x11E488): near 1041 of 1253 (481 after aligning).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_00121438.headers.diff.
 */
#include "ee_cache.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libvu0.h"

extern ModelInstance player_actor_data;
extern ActorCtrl *D_01ADDE60[];
void func_00122FD8(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 radius, f32 height, f32 *pos);

void func_0011E488(void) {
    s32 k;
    ModelHmdHeader *hmd;
    s32 slot_count;
    s32 prop_count;
    s32 count;
    s32 side;
    s32 landed_model;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR push;
    sceVu0FVECTOR down = {0.0f, -1.0f, 0.0f, 1.0f};
    sceVu0FVECTOR up = {0.0f, 1.0f, 0.0f, 1.0f};
    u8 landed[0x80];
    u8 skip[0x80];
    u8 kinds[0x80];
    f32 floors[0x80];
    f32 reach[0x80];
    ActorCtrl *ctrl;
    ModelInstance *actor;
    ModelInstance *other;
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
    s32 weight;
    s32 actor_count;
    s32 far;
    s32 i;
    s32 n;
    s32 tri;

    (void)down;
    (void)up;
    count = 0;
    side = game_work_state.alt_tex_table_active;
    actor_count = stage_control->active_slots;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    Memory_ZeroWords(landed, 0x40);
    ctrl = active_actor_slots;
    for (n = actor_count; n != 0; n--, ctrl++) {
        actor = ctrl->actor;
        if (!ctrl->falling) {
            ctrl->reset_flag = 0;
        }
        if (!ctrl->climbing) {
            ctrl->climb_frames = 0;
        }
        ctrl->unk_78 = 0;
        if (*(u64 *)actor & 0x60000) {
            continue;
        }
        if (actor->flags & 0x20) {
            continue;
        }
        if ((ctrl->flags & 2) && (ctrl->flags & 1)) {
            continue;
        }
        if ((actor->info->unk_34 & 1) != side) {
            continue;
        }
        floors[count] = 65536.0f;
        D_01ADDE60[count] = ctrl;
        reach[count] = actor->radius + actor->radius;
        count++;
    }
    if (count == 0) {
        return;
    }

    ctrl = active_actor_slots;
    for (i = 0; i < actor_count; i++, ctrl++) {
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
        if ((actor->info->unk_34 & 1) != side) {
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
                COLLISION_RESULT->hit = 0;
                core_w45_d_cylinder_cylinder(actor->pos, player_actor_data.pos, radius, height,
                        player_actor_data.radius, player_actor_data.height);
                if (COLLISION_HIT == 0) {
                    continue;
                }
                if (actor->pos[1] < player_actor_data.pos[1] - player_actor_data.height * 0.8f) {
                    actor->pos[1] = ctrl->floor_height = player_actor_data.pos[1] - player_actor_data.height;
                    ctrl->unk_78 |= 0xC;
                } else if (actor->pos[1] - actor->height * 0.8f < player_actor_data.pos[1]) {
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
                other = active_actor_slots[k].actor;
                if (other->flags & 4) {
                    continue;
                }
                if (other->flags & 2) {
                    continue;
                }
                if (other->flags & 0x20) {
                    continue;
                }
                if ((other->info->unk_34 & 1) != side) {
                    continue;
                }
                COLLISION_RESULT->hit = 0;
                core_w45_d_cylinder_cylinder(actor->pos, other->pos, radius, height, other->radius, other->height);
                if (COLLISION_HIT == 0) {
                    continue;
                }
                if (actor->pos[1] < other->pos[1] - other->height * 0.8f) {
                    actor->pos[1] = ctrl->floor_height = other->pos[1] - other->height;
                    ctrl->unk_78 |= 0xC;
                } else if (other->data->unk_1E6 >= weight &&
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
    }

    model = stage_model_slots;
    for (k = 0; k < slot_count; k++, model++) {
        if (model->flags & 0x20) {
            continue;
        }
        if (model->flags & 2) {
            continue;
        }
        if ((model->info->unk_34 & 1) != side) {
            continue;
        }
        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }
        range = hmd->radius;
        far = 0;
        for (i = count - 1; i != -1; i--) {
            ctrl = D_01ADDE60[i];
            actor = ctrl->actor;
            if ((skip[i] = Model_IsBeyondRangeXZ(model, actor->pos, reach[i] + range)) != 0) {
                far++;
            }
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
        for (i = count - 1; i != -1; i--) {
            if (skip[i]) {
                continue;
            }
            ctrl = D_01ADDE60[i];
            radius = reach[i];
            floor = floors[i];
            actor = ctrl->actor;
            pos[0] = actor->pos[0];
            height = actor->height;
            landed_model = actor->model_index;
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
                            func_00122FD8(entry[0].target, entry[1].target, entry[2].target, radius, height, pos);
                            if (COLLISION_HIT != 0) {
                                push[0] = pos[0] - COLLISION_POINT(0);
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                Vector_Copy(ctrl->fly_dir, (f32 *)0x70000030);
                                pos[0] = COLLISION_POINT(0) + push[0];
                                pos[2] = COLLISION_RESULT->point[2] + push[2];
                                ctrl->unk_78 |= 1;
                            }
                            tri--;
                            entry++;
                        } while (tri != 0);
                    } else if (entry->color[1] == 0xFF) {
                        pos[1] = actor->pos[1] - 80.0f;
                        do {
                            core_w45_d_drop_onto_triangle(entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                                landed[i] = 1;
                                floor = COLLISION_POINT(1);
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
            } else if (ctrl->flags & 2) {
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[0] == 0xFF) {
                        pos[1] = actor->pos[1];
                        do {
                            func_00122FD8(entry[0].target, entry[1].target, entry[2].target, radius, height, pos);
                            if (COLLISION_HIT != 0) {
                                push[0] = pos[0] - COLLISION_POINT(0);
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                Vector_Copy(ctrl->fly_dir, (f32 *)0x70000030);
                                pos[0] = COLLISION_POINT(0) + push[0];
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
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[1] == 0xFF) {
                        pos[1] = actor->pos[1] - 80.0f;
                        do {
                            core_w45_d_drop_onto_triangle(entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0) {
                                if (COLLISION_POINT(1) < floor) {
                                    floor = COLLISION_POINT(1);
                                }
                                landed[i] = 1;
                                landed_model = k;
                                ctrl->unk_78 |= 2;
                                kinds[i] = entry->color[2];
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
        }
    }

    model = stage_prop_model_slots;
    for (k = 0; k < prop_count; k++, model++) {
        if (model->flags & 2) {
            continue;
        }
        if ((model->info->unk_34 & 1) != side) {
            continue;
        }
        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }
        range = hmd->radius;
        far = 0;
        for (i = count - 1; i != -1; i--) {
            ctrl = D_01ADDE60[i];
            actor = ctrl->actor;
            if ((skip[i] = Model_IsBeyondRangeXZ(model, actor->pos, reach[i] + range)) != 0) {
                far++;
            }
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
        for (i = count - 1; i != -1; i--) {
            if (skip[i]) {
                continue;
            }
            ctrl = D_01ADDE60[i];
            radius = reach[i];
            floor = floors[i];
            actor = ctrl->actor;
            pos[0] = actor->pos[0];
            height = actor->height;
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
                            func_00122FD8(entry[0].target, entry[1].target, entry[2].target, radius, height, pos);
                            if (COLLISION_HIT != 0) {
                                push[0] = pos[0] - COLLISION_POINT(0);
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                Vector_Copy(ctrl->fly_dir, (f32 *)0x70000030);
                                pos[0] = COLLISION_POINT(0) + push[0];
                                pos[2] = COLLISION_RESULT->point[2] + push[2];
                                ctrl->unk_78 |= 1;
                            }
                            tri--;
                            entry++;
                        } while (tri != 0);
                    } else if (entry->color[1] == 0xFF) {
                        pos[1] = actor->pos[1] - 80.0f;
                        do {
                            core_w45_d_drop_onto_triangle(entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                                landed[i] = 1;
                                floor = COLLISION_POINT(1);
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
            } else if (ctrl->flags & 2) {
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[0] == 0xFF) {
                        pos[1] = actor->pos[1];
                        do {
                            func_00122FD8(entry[0].target, entry[1].target, entry[2].target, radius, height, pos);
                            if (COLLISION_HIT != 0) {
                                push[0] = pos[0] - COLLISION_POINT(0);
                                push[1] = 0.0f;
                                push[2] = pos[2] - COLLISION_RESULT->point[2];
                                Vector_Copy(ctrl->fly_dir, (f32 *)0x70000030);
                                sceVu0Normalize(push, push);
                                Vector_Scale(push, push, radius);
                                pos[0] = COLLISION_POINT(0) + push[0];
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
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[1] == 0xFF) {
                        pos[1] = actor->pos[1] - 80.0f;
                        do {
                            core_w45_d_drop_onto_triangle(entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                                landed[i] = 1;
                                floor = COLLISION_POINT(1);
                                ctrl->unk_78 |= 2;
                                kinds[i] = entry->color[2];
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
        }
    }

    for (i = count - 1; i != -1; i--) {
        ctrl = D_01ADDE60[i];
        actor = ctrl->actor;
        if (landed[i]) {
            if (kinds[i] == 1) {
                if (!(ctrl->flags & 8) && -50.0f < actor->pos[1] - ctrl->floor_height) {
                    ctrl->health = 0;
                    actor->unk_15A = 1;
                }
            } else if (kinds[i] == 2) {
                if (!(ctrl->flags & 8) && -50.0f < actor->pos[1] - ctrl->floor_height) {
                    ctrl->health = 0;
                    actor->unk_15A = kinds[i];
                }
            }
            if (actor->unk_15A != 1) {
                if (actor->pos[1] < floors[i]) {
                    ctrl->climbing = 0;
                    ctrl->climb_frames = 0;
                    if (!(ctrl->unk_78 & 8)) {
                        ctrl->floor_height = floors[i];
                        if (!(ctrl->flags & 8)) {
                            Actor_FallToFloor(ctrl);
                        }
                    }
                } else if (floors[i] < actor->pos[1]) {
                    ctrl->falling = 0;
                    ctrl->reset_flag = 0;
                    ctrl->floor_height = floors[i];
                    Actor_ClimbToFloor(ctrl);
                } else {
                    ctrl->climbing = 0;
                    ctrl->falling = 0;
                    ctrl->climb_frames = 0;
                    ctrl->reset_flag = 0;
                }
            }
        }
        if (actor->unk_15A == 1) {
            ctrl->floor_height = 65536.0f;
            Actor_FallToFloor(ctrl);
        }
    }
}
