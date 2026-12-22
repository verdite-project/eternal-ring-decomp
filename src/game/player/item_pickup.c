#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/libvu0.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/ui.h"

void Player_FindInteractionTarget(void) {
    f32 eye[4];
    Vec4 direction;
    sceVu0FMATRIX rot;
    ModelInstance *model;
    ModelInstance *next_model;
    ActorInfo *info;
    ModelHmdHeader *hmd;
    ModelHmdCursor strip;
    ModelHmdEntry *entry;
    ItemDrop *drop;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 yaw;
    f32 pitch;
    f32 hit_distance;
    f32 reach;
    f32 angle;
    f32 dy;
    f32 height_limit;
    s32 prop_count;
    s32 item_count;
    s32 active_side;
    s32 actor_count;
    s32 remaining;
    s32 triangles;
    s32 i;

    direction = D_00354380;
    yaw = PI - game_camera.rot[1];
    pitch = game_camera.rot[0];
    hit_distance = player_render_work.cam_dist;
    reach = hit_distance;
    active_side = game_work_state.active_stage_layer;
    if (PI < yaw) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    sceVu0RotMatrixX(rot, identity_matrix, pitch);
    sceVu0RotMatrixY(rot, rot, -yaw);
    Vector_Copy(eye, game_camera.pos);
    Vector_ApplyMatrix(&direction, rot, &direction);
    model = stage_actor_model_slots;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    item_count = stage_control->item_count;
    for (i = 0; i < actor_count; i++, model++) {
        info = model->info;
        if (info->interaction_script_id == 0) {
            continue;
        }

        if (model->flags & 4) {
            continue;
        }

        if (model->flags & 1) {
            continue;
        }

        if (!(model->flags & 0x100)) {
            if (model->flags & 2) {
                continue;
            }
        }

        if ((info->stage_layer & 1) != active_side) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, eye, reach + model->radius) != 0) {
            continue;
        }

        COLLISION_HIT = 0;
        Collision_TestSegmentCylinder(
                model->pos, eye, direction.vec, model->radius, model->height, hit_distance);
        if (COLLISION_RESULT->hit != 0) {
            hit_distance = COLLISION_DISTANCE;
            player_render_work.interaction_target = model;
        }
    }

    model = stage_prop_model_slots;
    for (i = 0; i < prop_count; model = next_model, i++) {
        next_model = model + 1;
        if (model->info->interaction_script_id == 0) {
            continue;
        }

        if (model->flags & 1) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        hmd = model->hmd_data;
        if (hmd == NULL) {
            continue;
        }

        if ((model->info->stage_layer & 1) != active_side) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, eye, reach + hmd->radius) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        dst = COLLISION_VERTS;
        remaining = hmd->vert_count;
        src = hmd->verts;
        do {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            remaining--;
        } while (remaining != 0);

        remaining = hmd->group_count;
        strip.group = hmd->groups;
        remaining--;
        while (remaining != -1) {
            entry = strip.group->entries;
            triangles = strip.group->entry_count - 2;
            triangles--;
            while (triangles != -1) {
                COLLISION_HIT = 0;
                Collision_TestRayTriangle(entry[0].target, entry[1].target, entry[2].target, eye,
                        direction.vec, hit_distance);
                if (COLLISION_RESULT->hit != 0) {
                    hit_distance = COLLISION_DISTANCE;
                    player_render_work.interaction_target = model;
                }

                triangles--;
                entry++;
            }

            strip.entry = entry + 2;
            remaining--;
        }
    }

    height_limit = player_render_work.height + 50.0f;
    model = stage_item_model_slots;
    for (i = 0; i < item_count; i++, model++) {
        if (model->flags & 1) {
            continue;
        }

        if ((model->info->stage_layer & 1) != active_side) {
            continue;
        }

        if (model->info->flags.fields.unk_05 != 0 &&
                !(game_work_state.accessory_flags & ACCESSORY_TRUE_SIGHT)) {
            continue;
        }

        if (!(Vec_DistanceXZ(eye, model->pos) < player_render_work.cam_dist)) {
            continue;
        }

        dy = player_render_work.eye_height_offset - model->pos[1];
        if (!(-50.0f < dy)) {
            continue;
        }

        if (!(dy < height_limit)) {
            continue;
        }

        angle = Vec_AngleXZ(eye, model->pos) - game_camera.rot[1];
        if (PI < angle) {
            angle -= TWO_PI;
        }

        if (angle < -PI) {
            angle += TWO_PI;
        }

        if (!(0.0f < angle)) {
            angle = -angle;
        }

        if (angle < 1.0f) {
            player_render_work.pickup_index = i;
            player_render_work.interaction_target = model;
        }
    }

    if (player_render_work.pickup_source == 0xFF) {
        return;
    }

    drop = item_drops;
    for (i = 0; i < 128; i++, drop++) {
        if (drop->active == 0) {
            continue;
        }

        model = drop->model;
        if (!(Vec_DistanceXZ(eye, model->pos) < player_render_work.cam_dist)) {
            continue;
        }

        dy = player_render_work.eye_height_offset - model->pos[1];
        if (!(-20.0f < dy)) {
            continue;
        }

        if (!(dy < height_limit)) {
            continue;
        }

        angle = Vec_AngleXZ(eye, model->pos) - game_camera.rot[1];
        if (PI < angle) {
            angle -= TWO_PI;
        }

        if (angle < -PI) {
            angle += TWO_PI;
        }

        if (!(0.0f < angle)) {
            angle = -angle;
        }

        if (angle < 1.0f) {
            player_render_work.interaction_target = model;
            player_render_work.pickup_source = 1;
            player_render_work.pickup_index = i;
        }
    }
}

s32 Player_UpdateItemPickup(void) {
    f32 eye[4];
    Vec4 goal;
    sceVu0FMATRIX view;
    sceVu0FMATRIX reserved; /* unused; retail reserves the frame */
    ModelInstance *model;
    f32 *item_pos;
    f32 hold_distance;
    f32 hold_lift;
    f32 yaw;
    f32 pitch;
    f32 facing;
    f32 turn;
    s32 id;

    (void)reserved;
    goal = D_00354380;
    if (player_render_work.pickup_source != 0) {
        model = item_drops[player_render_work.pickup_index].model;
    } else {
        model = &stage_item_model_slots[player_render_work.pickup_index];
    }

    id = model->info->item_id;
    if (id < 200) {
        hold_distance = 120.0f;
        hold_lift = 10.0f;
    } else if (id < 300) {
        hold_distance = 100.0f;
        hold_lift = -5.0f;
        if (id == 208) {
            hold_distance = 120.0f;
            hold_lift = 5.0f;
        }
    } else {
        hold_distance = 60.0f;
        if (id < 500) {
            hold_distance = 40.0f;
        }

        hold_lift = 0.0f;
    }

    if (player_render_work.pickup_frame == 1) {
        id = model->info->item_id;
        if (id < 200) {
            HudMessage_AddPrefixed(item_info_table[id].name, 0x777);
        } else if (id < 300) {
            HudMessage_AddPrefixed(ring_info_table[id - 200].name, 0x777);
        } else if (id < 500) {
            HudMessage_AddPrefixed(spell_entry_table[id - 300].name, 0x777);
        } else {
            HudMessage_AddPrefixed(magic_info_table[id - 500].name, 0x777);
        }
    }

    if (player_render_work.pickup_frame >= 5 && player_render_work.pickup_frame != 50 &&
            (pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
        player_render_work.pickup_frame = 50;
    }

    yaw = PI - game_camera.rot[1];
    pitch = game_camera.rot[0];
    if (PI < yaw) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    sceVu0RotMatrixX(view, identity_matrix, pitch);
    sceVu0RotMatrixY(view, view, -yaw);
    Vector_Copy(eye, game_camera.pos);
    Vector_ApplyMatrix(&goal, view, &goal);
    if (player_render_work.pickup_frame < 30) {
        Vector_Scale(&goal, &goal, hold_distance);
        Vector_Add(&goal, &goal, eye);
        goal.vec[1] += hold_lift;
        turn = game_camera.rot[1] + PI;
        if (PI < turn) {
            turn -= TWO_PI;
        }

        if (turn < -PI) {
            turn += TWO_PI;
        }

        facing = turn;
        turn -= model->rot[1];
        if (PI < turn) {
            turn = turn - PI - model->rot[1];
        } else if (turn < -PI) {
            turn = facing + TWO_PI - model->rot[1];
        }

        model->rot[1] = model->rot[1] + turn * 0.0625f;
        player_render_work.pickup_frame++;
    } else if (player_render_work.pickup_frame == 50) {
        Vector_Scale(&goal, &goal, -120.0f);
        Vector_Add(&goal, &goal, eye);
        turn = game_camera.rot[1] + PI;
        if (PI < turn) {
            turn -= TWO_PI;
        }

        if (turn < -PI) {
            turn += TWO_PI;
        }

        facing = turn;
        turn -= model->rot[1];
        if (PI < turn) {
            turn = turn - PI - model->rot[1];
        } else if (turn < -PI) {
            turn = facing + TWO_PI - model->rot[1];
        }

        if (-0.01f < turn && turn < 0.01f) {
            model->rot[1] = model->rot[1] + turn;
        } else {
            model->rot[1] = model->rot[1] + turn * 0.0625f;
        }
    } else {
        Vector_Scale(&goal, &goal, hold_distance);
        Vector_Add(&goal, &goal, eye);
        goal.vec[1] += hold_lift;
        turn = game_camera.rot[1] + PI;
        if (PI < turn) {
            turn -= TWO_PI;
        }

        if (turn < -PI) {
            turn += TWO_PI;
        }

        facing = turn;
        turn -= model->rot[1];
        if (PI < turn) {
            turn = turn - PI - model->rot[1];
        } else if (turn < -PI) {
            turn = facing + TWO_PI - model->rot[1];
        }

        if (-0.01f < turn && turn < 0.01f) {
            model->rot[1] = model->rot[1] + turn;
        } else {
            model->rot[1] = model->rot[1] + turn * 0.0625f;
        }
    }

    item_pos = model->pos;
    Vector_Subtract(&goal, &goal, item_pos);
    sceVu0DivVectorXYZ(&goal, &goal, 16.0f);
    Vector_Copy(eye, item_pos);
    Vector_Add(item_pos, item_pos, &goal);
    if (player_render_work.pickup_frame < 50) {
        return 0;
    }

    {
        Vector_Subtract(eye, item_pos, eye);
        eye[0] = eye[0] > 0.0f ? eye[0] : -eye[0];
        eye[1] = eye[1] > 0.0f ? eye[1] : -eye[1];
        eye[2] = eye[2] > 0.0f ? eye[2] : -eye[2];
        if (eye[0] < 2.0f && eye[1] < 2.0f && eye[2] < 2.0f) {
            id = model->info->item_id;
            if (id < 200) {
                if (++item_icon_flags[id] >= 99) {
                    item_icon_flags[id] = 99;
                }
            } else if (id < 300) {
                if (++ring_icon_flags[id - 200] >= 99) {
                    ring_icon_flags[id - 200] = 99;
                }
            } else if (id < 500) {
                if (++ring_owned_counts[id - 300] >= 99) {
                    ring_owned_counts[id - 300] = 99;
                }
            } else {
                if (++magic_level_table[id - 500] >= 99) {
                    magic_level_table[id - 500] = 99;
                }
            }

            if (player_render_work.pickup_source != 0) {
                item_drops[player_render_work.pickup_index].active = 0;
            } else {
                model->flags |= 1;
                stage_field_state_b[current_stage_id][player_render_work.pickup_index >> 3] |=
                        1 << (player_render_work.pickup_index & 7);
            }

            return 1;
        }
    }

    return 0;
}
