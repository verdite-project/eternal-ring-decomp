/* Entity directional spell spawn helpers (0x0012C3E8 - 0x0012C574). */
#include "common.h"
#include "entity/entity_w30_e.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/math.h"
#include "actor.h"

void *entity_w30_e_spawn_aimed_spell_at_offset(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx,
        f32 *spawn_pos, f32 offset_y, f32 offset_xz) {
    f32 aim_pos[4];
    f32 rot[4];
    f32 dir[4];
    f32 pi_val = HALF_PI;

    aim_pos[0] = ctrl->target_pos[0] + offset_xz * cosf(pi_val - ctrl->target_rot[1]);
    aim_pos[2] = ctrl->target_pos[2] + offset_xz * sinf(pi_val - ctrl->target_rot[1]);
    aim_pos[1] = ctrl->target_pos[1] + offset_y;
    Vector_Subtract(dir, aim_pos, spawn_pos);
    entity_w45_e_dir_to_wrapped_angles(rot, dir);
    rot[2] = rot[3] = 0.0f;

    return func_0012C360(ctrl, effect_id, attack_idx, spawn_pos, rot);
}

void *entity_w30_e_spawn_spell_dir(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir) {
    f32 rot[4];

    entity_w45_e_dir_to_wrapped_angles(rot, dir);
    rot[2] = rot[3] = 0.0f;

    return func_0012C360(ctrl, effect_id, attack_idx, pos, rot);
}
