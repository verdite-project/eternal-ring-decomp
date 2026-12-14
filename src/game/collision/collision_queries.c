#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "ee_cache.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/libvu0.h"

s32 Actor_TestTaggedBonesHitPlayer(ActorCtrl *ctrl, s32 kind) {
    f32 part_pos[4];
    f32 player_pos[4];
    ModelInstance *actor;
    s16 *tag;
    f32 radius_sq;
    f32 height;
    s32 i;
    s32 j;
    s32 part;
    s32 count;

    actor = ctrl->actor;
    radius_sq = player_render_work.radius * player_render_work.radius;
    player_pos[0] = game_camera.pos[0];
    player_pos[1] = player_render_work.eye_height_offset;
    height = player_render_work.height;
    player_pos[2] = game_camera.pos[2];
    tag = actor->data->sfx_ids;
    COLLISION_RESULT->hit = 0;
    for (i = 0; i < 32; i++, tag++) {
        if ((*tag & 0xE000) >> 13 == kind) {
            part = *tag & 0xFF;
            if (part == 0xFF) {
                return 0;
            }

            count = func_001141D0(actor, part);
            for (j = 0; j < count; j++) {
                func_00113ED8(actor, part, part_pos, j);
                core_w45_d_point_cylinder(part_pos, player_pos, radius_sq, height);
                if (COLLISION_RESULT->hit != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

INCLUDE_ASM(func_00120EF0);
INCLUDE_ASM(func_00121438);

void func_00121720(void) {
    sceVu0FVECTOR pos;
    sceVu0FVECTOR push;
    sceVu0FVECTOR up = { 0.0f, 1.0f, 0.0f, 1.0f };
    ModelInstance *model;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    ActorData *data;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 radius;
    f32 eye_offset;
    f32 eye;
    f32 floor;
    f32 drop_y;
    f32 range;
    s32 groups;
    s32 landed;
    s32 actor_count;
    s32 slot_count;
    s32 prop_count;
    s32 n;
    s32 i;
    s32 count;
    s32 side;
    u8 kind;

    (void)up;
    kind = 0;
    landed = 0;
    floor = 65536.0f;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    eye_offset = player_render_work.eye_height_offset;
    actor_count = stage_control->active_slots;
    side = game_work_state.alt_tex_table_active;
    model = stage_actor_model_slots;
    radius = player_render_work.radius;
    eye = game_camera.pos[1] + player_render_work.height;
    pos[0] = game_camera.pos[0];
    pos[1] = eye_offset;
    pos[2] = game_camera.pos[2];
    for (i = 0; i < actor_count; i++, model++) {
        data = model->data;
        if (model->flags & 4) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        if (!(data->unk_08 & 4)) {
            continue;
        }

        if ((model->info->unk_34 & 1) != side) {
            continue;
        }

        pos[1] = eye;
        COLLISION_RESULT->hit = 0;
        core_w45_d_cylinder_cylinder(
                pos, radius, player_render_work.height, model->pos, model->radius, model->height);
        if (COLLISION_HIT == 0) {
            continue;
        }

        push[0] = pos[0] - COLLISION_RESULT->point[0];
        push[1] = 0.0f;
        push[2] = pos[2] - COLLISION_RESULT->point[2];
        sceVu0Normalize(push, push);
        Vector_Scale(push, push, radius);
        pos[0] = COLLISION_RESULT->point[0] + push[0];
        pos[2] = COLLISION_POINT(2) + push[2];
    }

    model = stage_model_slots;
    for (i = 0; i < slot_count; i++, model++) {
        if ((model->info->unk_34 & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        range = hmd->radius + radius;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, game_camera.pos, range) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        n--;
        while (n != -1) {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        }

        n = hmd->vert_count % 3;
        p.group = hmd->groups;
        groups = hmd->group_count;
        n--;
        while (n != -1) {
            EE_PREFETCH(0, src + 1);
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }

        n = groups;
        do {
            entry = p.group->entries;
            count = p.group->entry_count - 2;
            if (entry->color[0] == 0xFF) {
                do {
                    pos[1] = eye;
                    func_00122FD8(entry[0].target, entry[1].target, entry[2].target, pos, radius,
                            player_render_work.height);
                    if (COLLISION_RESULT->hit != 0) {
                        push[0] = pos[0] - COLLISION_RESULT->point[0];
                        push[1] = 0.0f;
                        push[2] = pos[2] - COLLISION_RESULT->point[2];
                        sceVu0Normalize(push, push);
                        Vector_Scale(push, push, radius);
                        pos[0] = COLLISION_RESULT->point[0] + push[0];
                        pos[2] = COLLISION_RESULT->point[2] + push[2];
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else if (entry->color[1] == 0xFF) {
                drop_y = eye - 80.0f;
                do {
                    pos[1] = drop_y;
                    core_w45_d_drop_onto_triangle(
                            entry[0].target, entry[1].target, entry[2].target, pos);
                    if (COLLISION_RESULT->hit != 0 && COLLISION_RESULT->point[1] < floor) {
                        floor = COLLISION_RESULT->point[1];
                        kind = entry->color[2];
                        player_render_work.unk_166 = i;
                        landed = 1;
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else {
                entry += count;
            }

            p.entry = entry + 2;
            n--;
        } while (n != 0);
    }

    model = stage_prop_model_slots;
    for (i = 0; i < prop_count; i++, model++) {
        if (model->flags & 1) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        if ((model->info->unk_34 & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        range = hmd->radius + radius;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, game_camera.pos, range) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count;
        n /= 3u;
        n--;
        while (n != -1) {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        }

        n = hmd->vert_count % 3;
        p.group = hmd->groups;
        groups = hmd->group_count;
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }

        n = groups;
        do {
            entry = p.group->entries;
            count = p.group->entry_count - 2;
            if (entry->color[0] == 0xFF) {
                do {
                    EE_PREFETCH(0, entry + 1);
                    pos[1] = eye;
                    func_00122FD8(entry[0].target, entry[1].target, entry[2].target, pos, radius,
                            player_render_work.height);
                    if (COLLISION_RESULT->hit != 0) {
                        push[0] = pos[0] - COLLISION_RESULT->point[0];
                        push[1] = 0.0f;
                        push[2] = pos[2] - COLLISION_RESULT->point[2];
                        sceVu0Normalize(push, push);
                        Vector_Scale(push, push, radius);
                        pos[0] = COLLISION_RESULT->point[0] + push[0];
                        pos[2] = COLLISION_RESULT->point[2] + push[2];
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else if (entry->color[1] == 0xFF) {
                drop_y = eye - 80.0f;
                do {
                    EE_PREFETCH(0, entry + 1);
                    pos[1] = drop_y;
                    core_w45_d_drop_onto_triangle(
                            entry[0].target, entry[1].target, entry[2].target, pos);
                    if (COLLISION_RESULT->hit != 0 && COLLISION_RESULT->point[1] < floor) {
                        floor = COLLISION_RESULT->point[1];
                        kind = entry->color[2];
                        landed = 1;
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else {
                entry += count;
            }

            p.entry = entry + 2;
            n--;
        } while (n != 0);
    }

    if (landed) {
        if (eye < floor) {
            player_render_work.floor_height = floor;
            player_render_work.climbing = 0;
            player_render_work.climb_frames = 0;
            CALL_UNPROTOTYPED(s32, Player_FallToFloor, (void))();
            if (kind == 1 && -50.0f < player_render_work.eye_height_offset -
                                              player_render_work.floor_height) {
                game_work_state.unk_282 = game_work_state.max_hp;
                player_render_work.unk_163 = kind;
                player_render_work.unk_164 = 0x7FFF;
            }
        } else if (floor < player_render_work.eye_height_offset) {
            player_render_work.floor_height = floor;
            player_render_work.fall_frames = 0;
            player_render_work.falling = 0;
            Player_ClimbToFloor();
        } else {
            player_render_work.climbing = 0;
            player_render_work.falling = 0;
            player_render_work.climb_frames = 0;
            player_render_work.fall_frames = 0;
        }
    }

    game_camera.pos[0] = pos[0];
    game_camera.pos[2] = pos[2];
    game_work_state.cur_area = stage_model_slots[player_render_work.unk_166].info->area;
    game_work_state.unk_270 = 0xFF;
    /* retail passes the stage id to a function that takes nothing */
    CALL_UNPROTOTYPED(void, Stage_CullModelsByArea, (s32))(current_stage_id);
}

INCLUDE_ASM(func_001220A0);
INCLUDE_ASM(func_00122580);
