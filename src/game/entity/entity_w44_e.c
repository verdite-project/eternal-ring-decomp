/* Aimed bone spell spawn helper (0x0012C578 - 0x0012C62F). */
#include "common.h"
#include "entity/entity_w44_e.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/entity.h"

void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx) {
    f32 spawn_pos[4];
    f32 aim_angles[4];
    f32 wrapped_yaw;

    Model_FindFirstMarkerPosition(ctrl->actor, bone_idx, spawn_pos);
    entity_ctrl_calc_aim_angles(ctrl, aim_angles, spawn_pos);
    wrapped_yaw = aim_angles[1] + TWO_PI;
    aim_angles[1] = (wrapped_yaw - (f32)(s32)(wrapped_yaw / TWO_PI) * TWO_PI) - PI;

    return Actor_SpawnSpell(ctrl, effect_id, attack_idx, spawn_pos, aim_angles);
}
