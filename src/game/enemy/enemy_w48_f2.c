/* Enemy caster decision handler (0x001540C0 - 0x001541BB). */
#include "common.h"
#include "enemy/enemy_w48_f.h"
#include "actor.h"
#include "game/entity.h"
#include "game/enemy.h"

void enemy_w48_f_caster_decide(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_caster_ensure_summon(ctrl);
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = entity_rand_range(0x78, 0x12C);
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        entity_ai_reset_sub_timers(ctrl);
        ctrl->step_state++;
    /* fallthrough */
    case 2:
        if (enemy_w48_f_caster_move(ctrl, actor, 1) == 0) {
            return;
        }

        if (entity_w41_b_set_band_step_handler(ctrl, entity_caster_attack_a,
                    enemy_w48_f_caster_attack_b, NULL, NULL,
                    (EnemyW48FStepFn)entity_caster_idle) != NULL) {
            return;
        }

        if (ctrl->step_timer > ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w48_f_caster_spell);
        }

        break;
    }
}
