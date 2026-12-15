/* Target aiming and caster behaviour. */
#include "common.h"
#include "entity/entity_ai.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/enemy.h"

void entity_ai_aim_at_target(ActorCtrl *ctrl, ModelInstance *actor, f32 turn_rate) {
    f32 mat[4][4];
    f32 offset[4];
    f32 world_pos[4];
    f32 angles[4];
    f32 yaw;

    entity_build_xz_basis(mat, ctrl->target_pos, actor->pos);
    offset[0] = ACTOR_WORK(ctrl, ActorWorkLinked)->offset_x;
    offset[1] = ACTOR_WORK(ctrl, ActorWorkLinked)->offset_y;
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    Vector_ApplyMatrix(world_pos, mat, offset);
    Vector_Add(world_pos, ctrl->target_pos, world_pos);
    entity_calc_pitch_yaw_angles(angles, actor->pos, world_pos);
    entity_act_h_ease_angle_toward(&actor->rot[0], -angles[0], turn_rate);
    yaw = angles[1] + TWO_PI;
    yaw -= (f32)(s32)(yaw / TWO_PI) * TWO_PI;
    entity_act_h_ease_angle_toward(&actor->rot[1], yaw - PI, turn_rate);
}

void entity_caster_init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = NULL;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 2, 8, 2);
    ctrl->on_update = entity_caster_update;
    ctrl->on_hit_b = ctrl->on_hit_a = entity_caster_on_hit;
    ctrl->on_damage = (EntityAiDamageFn)entity_caster_on_die;
    ACTOR_AUX(ctrl, ActorAuxEvent)->ai_kind = 0x31;
    entity_w31_d_queue_step_handler(ctrl, entity_caster_idle);
}

void entity_caster_idle(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    entity_act_c_blend_channels(ctrl, 3, 0, ctrl->step_timer, 0x14, 1, 0.2f);
    if (entity_w41_b_set_band_step_handler(ctrl, enemy_w48_f_caster_decide,
                enemy_w48_f_caster_decide, enemy_w48_f_caster_decide, enemy_w48_f_caster_decide,
                NULL) != 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 1;
    }
}
