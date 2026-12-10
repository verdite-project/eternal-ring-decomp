/* Orb creature sweep attack state machine handler (0x00152AC8 - 0x00152B88). */
#include "common.h"
#include "map/map_w39_e.h"
#include "actor.h"
#include "game/entity.h"

extern void effect_orb_choose_mode(ActorCtrl *ctrl);
extern void effect_orb_set_linked_param(ActorCtrl *ctrl, f32 value);
extern void effect_orb_steer_hover(ActorCtrl *ctrl, ModelInstance *actor);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
extern s32 enemy_w48_f_set_linked_progress(ActorCtrl *ctrl, f32 scale);

void map_w39_e_orb_sweep_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    effect_orb_steer_hover(ctrl, actor);
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkLinked)->sub_action =
                func_0012C360(ctrl, 0xA9, 0, actor->pos, actor->rot);
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->sub_action == NULL) {
            return;
        }

        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = entity_rand_range(0x96, 0xB4);
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        effect_orb_set_linked_param(ctrl, actor->rot[1]);
        if (enemy_w48_f_set_linked_progress(
                    ctrl, entity_act_d_sin_quarter_turn(ctrl->step_timer,
                                  ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0])) != 0) {
            effect_orb_choose_mode(ctrl);
        }

        break;
    }
}
