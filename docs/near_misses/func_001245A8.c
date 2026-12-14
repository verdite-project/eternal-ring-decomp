/*
 * func_001245A8 (0x1245A8): near 121 of 399.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_001245A8.headers.diff.
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/libvu0.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/player.h"

extern const Vec4 D_00354380;

void func_001245A8(void) {
    f32 eye[4];
    Vec4 dir;
    sceVu0FMATRIX rot;
    ModelInstance *model;
    ActorInfo *info;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    ItemDrop *drop;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 yaw;
    f32 reach;
    f32 range;
    f32 angle;
    f32 dy;
    f32 height_limit;
    s32 prop_count;
    s32 item_count;
    s32 side;
    s32 count;
    s32 left;
    s32 groups;
    s32 n;
    s32 i;
    s32 prop;

    yaw = PI - game_camera.rot[1];
    reach = player_render_work.cam_dist;
    range = reach;
    side = D_001FFAA9[0];
    dir = D_00354380;
    if (PI < yaw) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    sceVu0RotMatrixX(rot, identity_matrix, game_camera.rot[0]);
    sceVu0RotMatrixY(rot, rot, -yaw);
    Vector_Copy(eye, game_camera.pos);
    Vector_ApplyMatrix(&dir, rot, &dir);
    model = stage_actor_model_slots;
    item_count = stage_control->item_count;
    prop_count = stage_control->prop_count;
    for (i = stage_control->active_slots; i != 0; i--, model++) {
        info = model->info;
        if (info->unk_6C == 0) {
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

        if ((info->unk_34 & 1) != side) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, eye, range + model->radius) != 0) {
            continue;
        }

        COLLISION_HIT = 0;
        Collision_TestSegmentCylinder(model->pos, eye, dir.vec, model->radius, model->height, reach);
        if (COLLISION_RESULT->hit != 0) {
            reach = COLLISION_DISTANCE;
            player_render_work.unk_F8 = model;
        }
    }

    model = stage_prop_model_slots;
    for (i = 0; i < prop_count; i++, model++) {
        info = model->info;
        if (info->unk_6C == 0) {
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

        if ((info->unk_34 & 1) != side) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, eye, range + hmd->radius) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        left = hmd->vert_count;
        src = hmd->verts;
        dst = COLLISION_VERTS;
        do {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            left--;
        } while (left != 0);

        groups = hmd->group_count;
        p.group = hmd->groups;
        groups--;
        while (groups != -1) {
            entry = p.group->entries;
            n = p.group->entry_count - 2;
            n--;
            while (n != -1) {
                COLLISION_HIT = 0;
                Collision_TestRayTriangle(entry[0].target, entry[1].target, entry[2].target, eye, dir.vec, reach);
                if (COLLISION_RESULT->hit != 0) {
                    reach = COLLISION_DISTANCE;
                    player_render_work.unk_F8 = model;
                }

                n--;
                entry++;
            }

            p.entry = entry + 2;
            groups--;
        }
    }

    height_limit = player_render_work.height + 50.0f;
    model = stage_item_model_slots;
    for (i = 0; i < item_count; i++, model++) {
        if (model->flags & 1) {
            continue;
        }

        info = model->info;
        if ((info->unk_34 & 1) != side) {
            continue;
        }

        if (info->unk_3D != 0 && !(game_work_state.mode_flags & 0x1000)) {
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
            player_render_work.unk_160 = i;
            player_render_work.unk_F8 = model;
        }
    }

    if (player_render_work.unk_161 == 0xFF) {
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
            player_render_work.unk_F8 = model;
            player_render_work.unk_161 = 1;
            player_render_work.unk_160 = i;
        }
    }
}
