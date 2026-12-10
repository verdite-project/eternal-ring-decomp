#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "sdk/math.h"

void ModelAnim_StepActiveClip(ModelInstance *model) {
    AnimBank *bank;
    AnimClip *clip;
    AnimTrack *track;
    AnimKeyframe *keyframe;
    Bone *bone;
    s32 i;
    s32 key;
    s32 n;
    f32 t;

    bank = model->anim_bank;
    clip = bank->clips[bank->active_slot];
    track = bank->tracks[bank->active_slot];
    for (i = 0; i < model->part_count; i++, track++) {
        bone = &model->bones[i];
        if (bone->skip_anim != 0 || track->keyframe_count == 0) {
            continue;
        }

        keyframe = &track->keyframes[bone->keyframe_idx];
        n = track->keyframe_count;
        key = bone->keyframe_idx;
        for (; key < n; key++, keyframe++) {
            if (bank->frame_timer < keyframe->frame_time) {
                break;
            }
        }

        if (key == track->keyframe_count) {
            bone->keyframe_idx = 0;
        } else if (key != 0) {
            keyframe--;
            bone->keyframe_idx = key - 1;
            t = (f32)(bank->frame_timer - keyframe->frame_time) / (f32)keyframe->duration;
            tex_ops_a_hermite_blend(bone->rot, keyframe->rot, keyframe[1].rot,
                    keyframe->rot_out_tan, keyframe[1].rot_in_tan, t);
            tex_ops_a_hermite_blend(bone->local_pos, keyframe->pos, keyframe[1].pos,
                    keyframe->pos_out_tan, keyframe[1].pos_in_tan, t);
        }
    }

    bank->frame_timer++;
    if (clip->duration < bank->frame_timer) {
        bank->frame_timer = 0;
    }
}

INCLUDE_ASM(func_00113460);
INCLUDE_ASM(func_00113688);

u8 *ModelAnim_CopyPartVerts(u8 *arena, ModelInstance *model) {
    sceVu0FVECTOR *src;
    s32 i;
    s32 j;

    arena += 0x10 - ((u32)arena & 0xF);
    for (i = 0; i < model->part_count; i++) {
        src = model->part_defs[i].verts;
        model->bones[i].verts = arena;
        for (j = 0; j < model->part_defs[i].vert_count; j++) {
            VEC4_COPY(arena, &src[j]);
            arena += 0x10;
        }
    }

    return arena;
}

INCLUDE_ASM(func_001139C8);

void func_00113AC8(ModelInstance *model, s32 part) {
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    s32 i;

    dst = model->part_defs[part].verts;
    src = model->bones[part].verts;
    for (i = 0; i < model->part_defs[part].vert_count; i++) {
        if (i == 5 || i == 7 || i == 0 || i == 1) {
            (*dst)[1] = (*src)[1] + 32.0f + sinf((f32)(game_frame_counter % 314) * 0.1f) * 32.0f;
        }

        dst++;
        src++;
    }
}

INCLUDE_ASM(func_00113C30);
INCLUDE_ASM(func_00113ED8);
INCLUDE_ASM(func_001141D0);
INCLUDE_ASM(func_00114450);
