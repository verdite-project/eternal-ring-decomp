#include "common.h"
#include "actor.h"
#include "game/entity.h"

void Actor_ResetAnimPose(ModelInstance *actor) {
    AnimBank *bank;
    Bone *bone;
    AnimKeyframe *keyframe;
    s32 i;

    i = 0;
    bank = actor->anim_bank;
    bone = actor->bones;
    if (actor->part_count != 0) {
        do {
            bone->skip_anim = 0;
            bone->anim_id = 0;
            bone->channel_mask = 1;
            bone->frame_timer = 0;
            bone->keyframe_idx = 0;
            keyframe = bank->tracks[0][i].keyframes;
            VEC4_COPY(bone->local_pos, keyframe->pos);
            VEC4_COPY(bone->rot, keyframe->rot);
            VEC4_COPY(bone->scale, keyframe->scale);
            i++;
            bone++;
        } while (i < actor->part_count);

        i = 0;
    }

    do {
        actor->channel_anims[i] = 0xFF;
        i++;
    } while ((u32)i < sizeof(actor->channel_anims));

    actor->anim_flags = 1;
    actor->loop_mask = 1;
}
