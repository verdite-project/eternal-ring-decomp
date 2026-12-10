#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/entity.h"
#include "game/sound.h"

INCLUDE_ASM(func_0012F9C0);

s32 Actor_PlaySfxRange(ActorCtrl *ctrl, s32 index, f32 range) {
    s32 param = (ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[index][1] << 16) |
                ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[index][0];

    return sound_ops_a_play_se_3d(
            ctrl->actor->data->sfx_ids[index + 16], param, ctrl->actor->pos, range);
}
