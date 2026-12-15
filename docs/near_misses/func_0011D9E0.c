/* Exact instruction comparison only. An actor-only landing can leave floor_model unset. */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/libvu0.h"

void func_0011D9E0(void) {
    sceVu0FVECTOR pos;
    sceVu0FVECTOR push;
    /* The stack frame keeps the upward direction even though it is never read. */
    Vec4 up = collision_up;
    s32 landed;
    ModelInstance *floor_model;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    ActorData *data;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 radius;
    f32 eye;
    f32 height;
    f32 floor;
    f32 actor_top;
    f32 diff;
    f32 range;
    s32 actor_count;
    s32 slot_count;
    s32 prop_count;
    s32 side;
    s32 n;
    s32 i;
    s32 count;
    s32 groups;
    s32 end;
    ModelInstance *model;
    s32 kind = 0;
    PlayerRenderWork *player;

    (void)up;
    end = -1;
    if (player_render_work.unk_C7 & 1) {
        return;
    }

    if (!player_render_work.falling) {
        player_render_work.fall_frames = 0;
    }

    if (!player_render_work.climbing) {
        player_render_work.climb_frames = 0;
    }

    landed = 0;
    floor = 65536.0f;
    actor_top = floor;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    side = game_work_state.active_stage_layer;
    model = stage_actor_model_slots;
    radius = player_render_work.radius;
    height = player_render_work.height;
    eye = player_render_work.eye_height_offset;
    pos[0] = game_camera.pos[0];
    pos[1] = game_camera.pos[1];
    pos[2] = game_camera.pos[2];
    for (i = 0; i < actor_count; i++, model++) {
        data = model->data;
        if (model->flags & 4) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        if (model->flags & 0x20) {
            continue;
        }

        if (!(data->unk_08 & 4)) {
            continue;
        }

        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        pos[1] = eye;
        COLLISION_RESULT->hit = 0;
        core_w45_d_cylinder_cylinder(pos, radius, height, model->pos, model->radius, model->height);
        if (COLLISION_HIT == 0) {
            continue;
        }

        if (model->pos[1] < eye - height * 0.8f) {
            model->pos[1] = pos[1] - height;
            continue;
        }

        if (!(model->ctrl->motion.fields.flags & 8) && eye < model->pos[1] - model->height * 0.8f) {
            actor_top = model->pos[1] - model->height;
            landed = 1;
            continue;
        }

        push[0] = pos[0] - model->pos[0];
        push[1] = 0.0f;
        push[2] = pos[2] - model->pos[2];
        sceVu0Normalize(push, push);
        Vector_Scale(push, push, radius + 0.1f);
        pos[0] = COLLISION_RESULT->point[0] + push[0];
        pos[2] = COLLISION_POINT(2) + push[2];
    }

    model = stage_model_slots;
    for (i = 0; i < slot_count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }

        if (model->flags & 0x20) {
            continue;
        }

        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        range = hmd->radius + radius;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, pos, range) != 0) {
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

        groups = hmd->group_count;
        p.group = hmd->groups;
        n = hmd->vert_count % 3;
        n--;
        /* A local bound keeps the entry test on the decremented count. */
        if (n != end) {
            do {
                EE_PREFETCH(0, src + 1);
                VU0_APPLY_LOADED_MATRIX(dst, src);
                src++;
                dst++;
                n--;
            } while (n != -1);
        }

        n = groups;
        do {
            entry = p.group->entries;
            count = p.group->entry_count - 2;
            if (entry->color[0] == 0xFF) {
                pos[1] = eye;
                do {
                    Collision_TestCylinderTriangle(
                            entry[0].target, entry[1].target, entry[2].target, pos, radius, height);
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
                pos[1] = eye - 80.0f;
                do {
                    core_w45_d_drop_onto_triangle(
                            entry[0].target, entry[1].target, entry[2].target, pos);
                    if (COLLISION_RESULT->hit != 0 && COLLISION_RESULT->point[1] < floor) {
                        floor = COLLISION_RESULT->point[1];
                        kind = entry->color[2] & 0xFF;
                        player_render_work.stage_floor_index = i;
                        floor_model = model;
                        landed = 1;
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else {
                entry += n;
            }

            p.entry = entry + 2;
            n--;
        } while (n != 0);
    }

    model = stage_prop_model_slots;
    for (i = 0; i < prop_count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }

        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        range = hmd->radius + radius;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, pos, range) != 0) {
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
                pos[1] = eye;
                do {
                    Collision_TestCylinderTriangle(
                            entry[0].target, entry[1].target, entry[2].target, pos, radius, height);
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
                pos[1] = eye - 80.0f;
                do {
                    core_w45_d_drop_onto_triangle(
                            entry[0].target, entry[1].target, entry[2].target, pos);
                    if (COLLISION_RESULT->hit != 0 && COLLISION_RESULT->point[1] < floor) {
                        floor = COLLISION_RESULT->point[1];
                        kind = entry->color[2] & 0xFF;
                        floor_model = model;
                        landed = 1;
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else {
                entry += n;
            }

            p.entry = entry + 2;
            n--;
        } while (n != 0);
    }

    if (landed) {
        if (actor_top < floor) {
            floor = actor_top;
        }

        if (eye < floor) {
            player = &player_render_work;
            player->climbing = 0;
            player->climb_frames = 0;
            player->floor_height = floor;
            /* Retail assumes an integer result at the fall call before testing the floor. */
            CALL_UNPROTOTYPED(s32, Player_FallToFloor, (void))();
            if (kind == 1) {
                goto check_damage;
            }

            if (kind == 2) {
                goto check_damage;
            }

            player->floor_kind = kind;
            goto platform;
        } else if (floor < eye) {
            player = &player_render_work;
            player->falling = 0;
            player->fall_frames = 0;
            player->floor_height = floor;
            /* The climb call uses the same implicit integer convention. */
            CALL_UNPROTOTYPED(s32, Player_ClimbToFloor, (void))();
            if (kind == 1) {
                goto check_damage;
            }

            if (kind == 2) {
                goto check_damage;
            }

            player->floor_kind = kind;
            goto platform;
check_damage:
            if (-50.0f < eye - player->floor_height) {
                u16 max_hp = game_work_state.max_hp;

                player->unk_164 = 0x7FFF;
                game_work_state.fall_damage = max_hp;
                player->floor_kind = kind;
            }
        } else {
            player_render_work.climbing = 0;
            player_render_work.falling = 0;
            player_render_work.climb_frames = 0;
            player_render_work.fall_frames = 0;
        }

platform:
        diff = floor - player_render_work.eye_height_offset;
        if (diff < 0.0f) {
            diff = -diff;
        }

        if (diff < 80.0f) {
            player_render_work.platform_active = 1;
            if (player_render_work.platform_actor != floor_model) {
                Vector_Copy(player_render_work.anchor_pos, floor_model->pos);
                Vector_Copy(player_render_work.anchor_rot, floor_model->rot);
            }

            player_render_work.platform_actor = floor_model;
        } else {
            player_render_work.platform_active = 0;
        }
    }

    game_camera.pos[0] = pos[0];
    game_camera.pos[2] = pos[2];
    game_work_state.cur_area =
            stage_model_slots[player_render_work.stage_floor_index].info->flags.fields.area;
}
