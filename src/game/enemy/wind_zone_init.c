#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void WindZone_Init(ActorCtrl *wind) {
    wind->on_update = wind_zone_think;
    wind->sub_flag_b = 1;
    wind->health = 0x7530;
    wind->on_damage = wind_zone_setup;
    entity_w31_d_queue_step_handler(wind, wind_zone_setup);
}
