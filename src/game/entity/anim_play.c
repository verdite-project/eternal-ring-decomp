#include "common.h"
#include "game/entity.h"
#include "game/gfx.h"

/* Advances the bones of the channels in channel_mask by frame_step frames and eases each one
   toward its keyframe pose by blend: the keyframe pair around the bone's timer is Hermite
   interpolated, and a bone whose clip ran out loops or holds on its last frame. */
void Actor_AdvanceAnim(ModelInstance *actor, s32 channel_mask, f32 blend, s32 frame_step) {
    AnimBank *bank;
    AnimTrack **tracks;
    Bone *bone;
    AnimTrack *track;
    AnimClip *clip;
    AnimKeyframe *keyframe;
    AnimKeyframe *next;
    s32 i;
    s32 key;
    f32 t;
    f32 rot[4];
    f32 pos[4];

    bank = actor->anim_bank;
    tracks = bank->tracks;
    bone = actor->bones;
    for (i = 0; i < actor->part_count; i++, bone++) {
        if (bone->skip_anim != 0 || !(bone->channel_mask & channel_mask)) {
            continue;
        }

        track = &tracks[bone->anim_id][i];
        clip = *(bone->anim_id + bank->clips);
        if (track->keyframes == NULL || track->keyframe_count == 0) {
            continue;
        }

        key = bone->keyframe_idx;
        if (bone->frame_timer < track->keyframes[key].frame_time) {
            key = 0;
        }

        keyframe = &track->keyframes[key];
        for (; key < track->keyframe_count - 1; key++, keyframe++) {
            if (bone->frame_timer < keyframe[1].frame_time) {
                break;
            }
        }

        bone->keyframe_idx = key;
        if (key + 1 < track->keyframe_count) {
            t = (f32)(bone->frame_timer - keyframe->frame_time) / (f32)keyframe->duration;
            next = keyframe + 1;
        } else {
            t = 1.0f;
            next = keyframe;
        }

        /* retail called the blend without a prototype in scope: t goes over as a double */
        CALL_UNPROTOTYPED(void, tex_ops_a_hermite_blend, (f32 *, f32 *, f32 *, f32 *, f32 *, f64))(
                rot, keyframe->rot, next->rot, keyframe->rot_out_tan, next->rot_in_tan, t);
        CALL_UNPROTOTYPED(void, tex_ops_a_hermite_blend, (f32 *, f32 *, f32 *, f32 *, f32 *, f64))(
                pos, keyframe->pos, next->pos, keyframe->pos_out_tan, next->pos_in_tan, t);
        bone->frame_timer += frame_step;
        bone->rot[0] += (rot[0] - bone->rot[0]) * blend;
        bone->rot[1] += (rot[1] - bone->rot[1]) * blend;
        bone->rot[2] += (rot[2] - bone->rot[2]) * blend;
        bone->local_pos[0] += (pos[0] - bone->local_pos[0]) * blend;
        bone->local_pos[1] += (pos[1] - bone->local_pos[1]) * blend;
        bone->local_pos[2] += (pos[2] - bone->local_pos[2]) * blend;
        if (clip->duration < bone->frame_timer) {
            if (actor->loop_mask & channel_mask) {
                bone->frame_timer %= clip->duration;
                bone->keyframe_idx = 0;
            } else {
                bone->frame_timer = clip->duration;
            }
        }
    }
}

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
