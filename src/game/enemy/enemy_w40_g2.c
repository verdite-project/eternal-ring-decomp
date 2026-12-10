/* Wyvern tail aim update handler (0x00157258 - 0x001573CB). */
#include "common.h"
#include "enemy/enemy_w40_g.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "sdk/math.h"

void enemy_w40_g_update_tail_aim(EnemyW40GCtrl *ctrl, ModelInstance *actor) {
    f32 aim_pos[4];
    f64 abs_yaw;
    f32 yaw;
    f32 dist;
    f32 angle;

    Vector_Copy(aim_pos, ctrl->target_pos);
    abs_yaw = ctrl->aim_yaw_rate;
    if (abs_yaw < 0.0) {
        abs_yaw = -abs_yaw;
    }

    if (abs_yaw > (f64)0.01f) {
        yaw = entity_act_d_wrap_angle_add(
                entity_calc_xz_yaw(actor->pos, aim_pos), ctrl->aim_yaw_rate);
        dist = Vec_DistanceXZ(actor->pos, aim_pos);
        angle = HALF_PI - yaw;
        aim_pos[0] = actor->pos[0] + (dist * cosf(angle));
        aim_pos[2] = actor->pos[2] + (dist * sinf(angle));
    }

    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0x27, 0xB, aim_pos, &D_00330350, D_0035C100);
    entity_w31_a_update_actor_matrices(actor);
    func_0012DF90(
            actor, 0x28, 0x27, aim_pos, &D_00330340, D_0035C104, -D_0035C0E8 * ctrl->speed_scale);
    entity_w31_a_update_actor_matrices(actor);
}
