#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/player.h"

void OrbStalker_Init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx = NULL;
    ACTOR_WORK(ctrl, ActorWorkOrb)->orb_pos = NULL;
    map_w31_j_stalker_update_orb(ctrl, ctrl->actor);
    ctrl->on_hit_a = player_stalker_on_hit;
    ctrl->on_hit_b = player_stalker_on_hit;
    ctrl->unk_F8 = player_stalker_on_event;
    ctrl->on_update = map_w31_j_stalker_update;
    ctrl->on_alert = map_w31_j_stalker_nop;
    ctrl->sight_range = 2250000.0f;
    ctrl->unk_E0 = player_stalker_on_die_fx;
    ctrl->on_damage = player_stalker_on_die;
    entity_w31_d_queue_step_handler(ctrl, player_stalker_idle);
}
