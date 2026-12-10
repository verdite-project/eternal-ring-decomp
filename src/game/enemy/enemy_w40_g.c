/* Wyvern wing phase aiming handler (0x00157018 - 0x001570F4). */
#include "common.h"
#include "enemy/enemy_w40_g.h"
#include "actor.h"
#include "game/enemy.h"

void enemy_w40_g_update_wing_aim(ActorCtrl *ctrl) {
    s32 phase = ACTOR_WORK(ctrl, ActorWorkAim)->phase;
    f32 offset_y;

    switch (phase) {
    case 0:
        offset_y = 0.0f;
        if (ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer > 10) {
            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
            phase = 1;
        }

        break;
    case 1:
        offset_y = -10000.0f;
        if (ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer > 60) {
            phase = 2;
        }

        break;
    case 2:
        break;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->phase = phase;
    if (ACTOR_WORK(ctrl, ActorWorkAim)->phase < 2) {
        enemy_wyvern_aim_wing(ctrl, 0x17, offset_y, 4.0f);
        enemy_wyvern_aim_wing(ctrl, 0x18, offset_y, 4.0f);
    }
}
