/* Map beholder death sequence step handler (0x001494A0 - 0x001496E3). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void map_w46_a_beholder_die_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 scale;
    f32 pulse;
    ActorInfo *info;
    u16 bone_state;

    switch (ctrl->step_state) {
    case 0:
        map_beholder_set_voice(ctrl, 1, 1300.0f);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        scale = 0.9f;
        entity_w31_d_scale_velocity_and_move(ctrl, scale);
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] *= scale;
        ACTOR_WORK(ctrl, ActorWorkAim)->move_speed *= scale;
        if ((entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 0x1E, 1, 0.4f) != 0) &&
                (ctrl->step_timer >= 0x5B)) {
            ctrl->step_state += 1;
        }

        break;
    case 2:
        map_beholder_set_hover_params(ctrl, D_0035BDA8, D_0035BDAC, D_0035BDB0, D_0035BDB4);
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
    /* fallthrough */
    case 3:
        bone_state = actor->bones[0].frame_timer;
        if ((bone_state == 0) || (bone_state == 0x10) || (bone_state == 0x20)) {
            map_beholder_spawn_beam(ctrl, actor, 0);
        }

        Beholder_DriftTowardTarget(ctrl, actor);
        if (ctrl->step_timer >= 0x123) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 4:
        scale = 0.8f;
        entity_w31_d_scale_velocity_and_move(ctrl, scale);
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] *= scale;
        ACTOR_WORK(ctrl, ActorWorkAim)->move_speed *= scale;
        if (ctrl->step_timer < 0xA) {
            pulse = entity_act_d_sin_quarter_turn(ctrl->step_timer, 0xA) + 1.0f;
            info = actor->info;
            actor->scale[0] = info->base_scale[0] * pulse;
            actor->scale[1] = info->base_scale[1] * pulse;
            actor->scale[2] = info->base_scale[2] * pulse;
        } else {
            ctrl->motion.fields.flags |= 4;
            entity_free_voice(ctrl, 1);
            Actor_SpawnSpell(ctrl, 0x95, 2, actor->pos, actor->rot);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 5:
        if (ctrl->step_timer >= 0x1F) {
            entity_act_e_deactivate(ctrl);
        }

        break;
    }
}
