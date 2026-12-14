#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"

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
INCLUDE_ASM(func_00121720);
INCLUDE_ASM(func_001220A0);
INCLUDE_ASM(func_00122580);
