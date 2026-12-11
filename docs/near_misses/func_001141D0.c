/*
 * func_001141D0 (0x1141D0): near 9 of 160.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001141D0.headers.diff.
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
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
void func_00113ED8(ModelInstance *actor, s32 bone_idx, f32 *out_pos, s32 skip) {
    /* unused; gives the retail frame size */
    sceVu0FMATRIX unused;
    sceVu0FVECTOR *verts;
    ModelStripCursor strip;
    ModelPacketCursor p;
    ModelVertex *vert;
    s32 bone;
    s32 part;
    s32 i;
    s32 strips;
    s32 n;

    (void)unused;
    bone = func_00114450((s32)actor, bone_idx);
    if (actor->render_flags & 1) {
        part = actor->anim_bank->tracks[actor->anim_bank->active_slot][bone].part_index;
        if (part == 0xFFFF) {
            return;
        }
    } else {
        part = bone;
    }

    if (actor->render_flags & 0x8000) {
        goto walk_packet;
    }

    verts = actor->part_defs[part].verts;
    strip.head = actor->part_defs[part].strips;
    strips = actor->part_defs[part].strip_count;
    do {
        n = strip.head->tri_count;
        strip.head++;
        do {
            if (254.9f < strip.vert->color[0] && strip.vert->color[1] < 0.1f
                    && strip.vert->color[2] < 0.1f) {
                break;
            }

            n--;
            strip.vert++;
        } while (n != 0);

        if (n != 0) {
            if (skip == 0) {
                goto found_strip_vert;
            }

            skip--;
            strip.vert += n;
        }

        strips--;
    } while (strips != 0);

    return;

found_strip_vert:
    Vector_ApplyMatrix(out_pos, actor->bones[bone].mat, verts[strip.vert->vert_index]);
    return;

found_packet_vert:
    Vector_Copy(out_pos, vert->pos);
    goto apply;

walk_packet:
    p.byte = actor->omd_packet_end;
    for (i = 0; i < actor->part_count; i++) {
        if (actor->render_flags & 1) {
            part = actor->anim_bank->tracks[actor->anim_bank->active_slot][i].part_index;
            if (part == 0xFFFF) {
                continue;
            }
        } else {
            part = i;
        }

        if (i != bone) {
            p.byte += 0x30;
            strips = actor->omd_slots[part].strip_count;
            do {
                strips--;
                n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                p.head++;
                p.vert += n;
                p.byte += 0x10;
            } while (strips != 0);
        } else {
            strips = actor->omd_slots[part].strip_count;
            p.byte += 0x30;
            do {
                vert = &p.vert[2];
                n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                do {
                    if (vert->color[1] < 0.1f && 254.9f < vert->color[0]) {
                        break;
                    }

                    n--;
                    vert++;
                } while (n != 0);

                if (n != 0) {
                    if (skip == 0) {
                        goto found_packet_vert;
                    }

                    skip--;
                    vert += n;
                }

                strips--;
                p.vert = vert;
                p.byte += 0x10;
            } while (strips != 0);
        }
    }

    return;

apply:
    Vector_ApplyMatrix(out_pos, actor->bones[bone].mat, out_pos);
}

s32 func_001141D0(ModelInstance *actor, s32 bone_idx) {
    /* unused; gives the retail frame size */
    sceVu0FMATRIX unused;
    ModelStripCursor strip;
    ModelPacketCursor p;
    s32 bone;
    s32 part;
    s32 count;
    s32 i;
    s32 n;

    (void)unused;
    count = 0;
    bone = func_00114450((s32)actor, bone_idx);
    if (actor->render_flags & 1) {
        part = actor->anim_bank->tracks[actor->anim_bank->active_slot][bone].part_index;
        if (part == 0xFFFF) {
            return;
        }
    } else {
        part = bone;
    }

    if (actor->render_flags & 0x4000) {
        strip.head = actor->part_defs[part].strips;
        part = actor->part_defs[part].strip_count;
        do {
            n = strip.head->tri_count;
            part--;
            strip.head++;
            do {
                if (254.9f < strip.vert->color[0] && strip.vert->color[1] < 0.1f
                        && strip.vert->color[2] < 0.1f) {
                    count++;
                    break;
                }

                n--;
                strip.vert++;
            } while (n != 0);

            strip.vert += n;
        } while (part != 0);
    } else {
        p.byte = actor->omd_packet_end;
        for (i = 0; i < actor->part_count; i++) {
            if (actor->render_flags & 1) {
                n = actor->anim_bank->tracks[actor->anim_bank->active_slot][i].part_index;
                if (n == 0xFFFF) {
                    continue;
                }

                part = n;
            } else {
                part = i;
            }

            if (i != bone) {
                p.byte += 0x30;
                part = actor->omd_slots[part].strip_count;
                do {
                    part--;
                    n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                    p.head++;
                    p.vert += n;
                    p.byte += 0x10;
                } while (part != 0);
            } else {
                p.byte += 0x30;
                part = actor->omd_slots[part].strip_count;
                do {
                    part--;
                    n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                    p.head++;
                    do {
                        if (p.vert->color[1] < 0.1f && 254.9f < p.vert->color[0]) {
                            count++;
                            break;
                        }

                        n--;
                        p.vert++;
                    } while (n != 0);

                    p.vert += n;
                    p.byte += 0x10;
                } while (part != 0);
            }
        }
    }

    return count;
}

INCLUDE_ASM(func_00114450);
