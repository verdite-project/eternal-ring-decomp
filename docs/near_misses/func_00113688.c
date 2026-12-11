/*
 * func_00113688 (0x113688): near 21 of 167.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "sdk/math.h"

void func_001132B0(ModelInstance *model) {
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
            tex_ops_a_hermite_blend(bone->rot, keyframe->rot, keyframe[1].rot, keyframe->rot_out_tan,
                    keyframe[1].rot_in_tan, t);
            tex_ops_a_hermite_blend(bone->local_pos, keyframe->pos, keyframe[1].pos, keyframe->pos_out_tan,
                    keyframe[1].pos_in_tan, t);
        }
    }
    bank->frame_timer++;
    if (clip->duration < bank->frame_timer) {
        bank->frame_timer = 0;
    }
}
INCLUDE_ASM(func_00113460);
typedef union { f32 f; s32 i; } TestU;
s32 func_00113688(ModelInstance *model, u8 slot, f32 amount, f32 step_min, f32 step_max) {
    AnimTrack *track;
    AnimKeyframe *keyframe;
    Bone *bone;
    s32 settled;
    s32 i;
    f32 step;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;

    settled = 0;
    track = model->anim_bank->tracks[slot];
    {
        for (i = 0; i < model->part_count; i++, track++) {
            if (model->bones[i].skip_anim != 0 || (keyframe = track->keyframes) == NULL) {
                settled++;
                continue;
            }
            step = (keyframe->rot[0] - model->bones[i].rot[0]) * amount;
            if (step < step_min) {
                step = step_min;
            }
            if (step_max < step) {
                step = step_max;
            }
            model->bones[i].rot[0] += step;
            rot_x = keyframe->rot[0] - model->bones[i].rot[0];
            step = (keyframe->rot[1] - model->bones[i].rot[1]) * amount;
            if (step < step_min) {
                step = step_min;
            }
            if (step_max < step) {
                step = step_max;
            }
            model->bones[i].rot[1] += step;
            rot_y = keyframe->rot[1] - model->bones[i].rot[1];
            step = (keyframe->rot[2] - model->bones[i].rot[2]) * amount;
            if (step < step_min) {
                step = step_min;
            }
            if (step_max < step) {
                step = step_max;
            }
            model->bones[i].rot[2] += step;
            rot_z = keyframe->rot[2] - model->bones[i].rot[2];
            model->bones[i].rot[3] = keyframe->rot[3];
            model->bones[i].local_pos[0] += (keyframe->pos[0] - model->bones[i].local_pos[0]) * amount;
            pos_x = keyframe->pos[0] - model->bones[i].local_pos[0];
            model->bones[i].local_pos[1] += (keyframe->pos[1] - model->bones[i].local_pos[1]) * amount;
            pos_y = keyframe->pos[1] - model->bones[i].local_pos[1];
            model->bones[i].local_pos[2] += (keyframe->pos[2] - model->bones[i].local_pos[2]) * amount;
            pos_z = keyframe->pos[2] - model->bones[i].local_pos[2];
            ((TestU *)&model->bones[i].local_pos[3])->f = keyframe->pos[3];
            if (rot_x > -0.001f && rot_x < 0.001f && rot_y > -0.001f && rot_y < 0.001f && rot_z > -0.001f
                    && rot_z < 0.001f && pos_x > -1.0f && pos_x < 1.0f && pos_y > -1.0f && pos_y < 1.0f
                    && pos_z > -1.0f && pos_z < 1.0f) {
                settled++;
            }
        }
        if (settled < model->part_count) {
            return 0;
        }
    }
    tex_ops_a_select_anim_slot((s32)model, slot);
    return 1;
}

u8 *func_00113920(u8 *arena, ModelInstance *model) {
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
