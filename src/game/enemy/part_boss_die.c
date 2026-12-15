#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

void PartBoss_Die(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 pos[4];
    f32 offset[4];
    f32 speed;

    switch (ctrl->step_state) {
    case 0:
        if (entity_w41_b_has_entity_id(ctrl->child, 0x20) != 0) {
            entity_play_sfx_1c6(ctrl);
            ctrl->child->motion.fields.flags |= 0x80;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = actor->bones[23].mat[3][0];
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = actor->bones[23].mat[3][1];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = actor->bones[23].mat[3][2];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = -D_0035BB68;
    /* fall through */
    case 1:
        offset[0] = 0.0f;
        offset[1] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
        offset[2] = 0.0f;
        offset[3] = 0.0f;
        Vector_ApplyMatrix(pos, actor->bones[23].mat, offset);
        Vector_Add(pos, pos, actor->bones[23].mat[3]);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] *= D_0035BB6C;
        PartBoss_SolveNeckChain(actor, pos);
        entity_act_h_ease_angle_toward(&actor->bones[23].rot[0], 0.0f, 10.0f);
        entity_act_h_ease_angle_toward(&actor->bones[23].rot[1], 0.0f, 10.0f);
        entity_act_h_ease_angle_toward(&actor->bones[23].rot[2], 0.0f, 10.0f);
        Actor_PlayAnim(actor, 1, 2, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 2, ctrl->step_timer, 0x1E, 0.1f, 0) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 0.0f;
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (ctrl->step_timer >= 0x1F) {
            ctrl->step_state++;
        }

        break;
    case 3:
        speed = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] + 0.4f;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = speed;
        if (speed > 50.0f) {
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 50.0f;
        }

        if (collision_act_c_ease_tail_pitch_zero(
                    ctrl, actor, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] * PI / 180.0f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 4:
        if (ctrl->step_timer >= 0x1F) {
            entity_act_e_deactivate(ctrl);
            if (entity_w41_b_has_entity_id(ctrl->child, 0x20) != 0) {
                entity_act_e_deactivate(ctrl->child);
            }
        }

        break;
    }
}
