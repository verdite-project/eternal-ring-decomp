/*
 * func_00121438 (0x121438): near 14 of 186 (15 after aligning).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_00121438.headers.diff.
 */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

s32 func_00121438(f32 *pos, f32 *out_y) {
    ModelInstance *model;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdCursor q;
    sceVu0FVECTOR *src;
    f32 floor;
    s32 kind;
    s32 side;
    s32 count;
    s32 i;
    s32 n;
    s32 groups;
    s32 tri;
    /* never read; retail reserves its stack space */
    f32 unused[4];

    (void)unused;
    side = game_work_state.alt_tex_table_active;
    kind = -1;
    floor = 65536.0f;
    count = stage_control->slot_count;
    model = stage_model_slots;
    for (i = 0; i < count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }
        if (model->flags & 0x20) {
            continue;
        }
        if ((model->info->unk_34 & 1) != side) {
            continue;
        }
        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }
        if (Model_IsBeyondRangeXZ(model, pos, hmd->radius) != 0) {
            continue;
        }
        Vu0_LoadMatrix(model->world_mat);
        q.vert = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        do {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(q.vert, q.vert + 1, q.vert + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            q.vert += 3;
        } while (n != 0);
        n = hmd->vert_count % 3;
        groups = hmd->group_count;
        p.group = hmd->groups;
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(q.vert, src);
            src++;
            q.vert++;
            n--;
        }
        n = groups;
        do {
            q.entry = p.group->entries;
            tri = p.group->entry_count - 2;
            if (q.entry->color[1] == 0xFF) {
                if (q.entry->color[2] != 1) {
                    do {
                        core_w45_d_drop_onto_triangle(
                                q.entry[0].target, q.entry[1].target, q.entry[2].target, pos);
                        if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                            floor = COLLISION_POINT(1);
                            kind = q.entry->color[2];
                        }
                        tri--;
                        q.entry++;
                    } while (tri != 0);
                } else {
                    q.entry += tri;
                }
            } else {
                q.entry += tri;
            }
            p.entry = q.entry + 2;
            n--;
        } while (n != 0);
    }
    *out_y = floor;

    return kind + 1;
}
