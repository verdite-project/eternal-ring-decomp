/* Entity boss model part flag helper (0x00127180 - 0x00127194). */
#include "common.h"
#include "entity/entity_act_a.h"
#include "actor.h"
#include "game/entity.h"

void entity_act_a_set_boss_flag(void) {
    stage_actor_model_slots[2].bones[0x15].hidden = 1;
}
