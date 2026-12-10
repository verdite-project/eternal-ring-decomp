/* Collision channel animation selection helpers (0x0013D4D0 - 0x0013D5D0). */
#include "common.h"
#include "collision/collision_w42_d.h"
#include "collision/collision_w31_f.h"
#include "game/entity.h"

s32 collision_w42_d_play_channel_anim_a(ActorCtrl *ctrl) {
    s32 next_anim;

    switch (collision_w31_f_get_anim_channel(ctrl)) {
    case 9:
        next_anim = 0xA;
        break;
    case 8:
    case 10:
        next_anim = 9;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        next_anim = 8;
        break;
    }

    func_0012B540(ctrl->actor, 1, next_anim, 0);

    return next_anim;
}

s32 collision_w42_d_play_channel_anim_b(ActorCtrl *ctrl) {
    s32 next_anim;

    switch (collision_w31_f_get_anim_channel(ctrl)) {
    case 0:
    case 11:
    case 12:
        next_anim = 0;
        break;
    case 9:
        next_anim = 0xC;
        break;
    default:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        next_anim = 0xB;
        break;
    }

    func_0012B540(ctrl->actor, 1, next_anim, 0);

    return next_anim;
}
