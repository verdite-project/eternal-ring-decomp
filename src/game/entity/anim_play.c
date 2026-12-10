#include "common.h"
#include "include_asm.h"
#include "game/entity.h"

INCLUDE_ASM(func_0012B240);

s32 Actor_PlayAnim(ModelInstance *actor, s32 channel, s32 anim_id, s32 loop) {
    s32 channel_bit;
    s32 bone_idx;
    Bone *bone;

    if (anim_id < 0 || anim_id >= actor->anim_bank->clip_count) {
        return 0;
    }

    channel_bit = (s16)(1 << channel);
    if (loop != 0) {
        actor->loop_mask |= channel_bit;
    } else {
        actor->loop_mask &= ~channel_bit;
    }

    actor->anim_flags |= channel_bit;
    actor->channel_anims[channel] = anim_id;
    bone = actor->bones;
    for (bone_idx = 0; bone_idx < actor->part_count; bone_idx++, bone++) {
        if (bone->skip_anim == 0 && (bone->channel_mask & channel_bit)) {
            bone->keyframe_idx = 0;
            bone->anim_id = anim_id;
            bone->frame_timer = 0;
        }
    }

    return 1;
}
