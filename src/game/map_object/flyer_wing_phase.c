#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map_object.h"

f32 Flyer_GetAnimPhase(ActorCtrl *ctrl, s32 check_anim) {
    u16 frame;

    if (ctrl->actor->channel_anims[1] != ACTOR_WORK(ctrl, ActorWorkAim)->track_target) {
        return 0.0f;
    }

    frame = ctrl->actor->bones[10].frame_timer;
    if (check_anim != 0 && frame == 20) {
        Actor_PlaySfx(ctrl, 2);
    }

    return 2.0f * ((f32)frame / (f32)entity_act_c_get_anim_duration(ctrl->actor,
                                        ACTOR_WORK(ctrl, ActorWorkAim)->track_target)) +
           -1.0f;
}
