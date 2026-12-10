/* Map beholder hit and extra reaction callbacks. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_play_sfx_1c4(ActorCtrl *ctrl);
extern s32 effect_push_step_primary(ActorCtrl *ctrl, s32 anim_base);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_w46_a_beholder_hover_step(ActorCtrl *ctrl, ModelInstance *actor);

void map_beholder_on_hit(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] +=
                entity_act_h_rand_signed_range_f32(D_0035BDB8, D_0035BDBC);
        ACTOR_WORK(ctrl, ActorWorkAim)->move_speed +=
                entity_act_h_rand_signed_range_f32(D_0035BDB8, D_0035BDBC);
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] *= D_0035BDC0;
        ACTOR_WORK(ctrl, ActorWorkAim)->move_speed *= D_0035BDC0;
    }

    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w46_a_beholder_hover_step);
    }
}

void map_beholder_on_extra(ActorCtrl *ctrl) {
    entity_play_sfx_1c4(ctrl);
}
