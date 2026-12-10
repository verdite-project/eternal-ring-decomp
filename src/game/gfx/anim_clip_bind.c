#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

u8 *ModelAnim_BindClip(u8 *data, ModelInstance *model, s32 relocate) {
    AnimBank *bank;
    AnimClipCursor cursor;
    AnimTrack *track;
    AnimKeyframeAddr keys;
    Bone *bones;
    s32 i;
    s32 j;
    u16 part;

    bank = model->anim_bank;
    bank->frame_timer = 0;
    bank->active_slot = bank->clip_count++;
    model->render_flags |= 1;
    cursor.byte = data;
    bank->clips[bank->active_slot] = cursor.clip;
    cursor.byte += sizeof(AnimClip);
    model->part_count = bank->clips[bank->active_slot]->part_count;
    if (model->bones == NULL) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }

    bank->tracks[bank->active_slot] = cursor.track;
    cursor.byte += model->part_count * sizeof(AnimTrack);
    for (i = 0; i < model->part_count; i++) {
        bones = model->bones;
        bones[i].keyframe_idx = 0;
        if (relocate != 0) {
            keys.ptr = bank->tracks[bank->active_slot][i].keyframes;
            if (keys.ptr != NULL) {
                keys.offset = (u32)data + keys.offset;
                bank->tracks[bank->active_slot][i].keyframes = keys.ptr;
            }
        }

        if (bank->tracks[bank->active_slot][i].child_offset != 0) {
            bones[i].child =
                    &bones[(bank->tracks[bank->active_slot][i].child_offset - sizeof(AnimClip)) /
                            sizeof(AnimTrack)];
        } else {
            bones[i].child = NULL;
        }

        if (bank->tracks[bank->active_slot][i].sibling_offset != 0) {
            bones[i].sibling =
                    &bones[(bank->tracks[bank->active_slot][i].sibling_offset - sizeof(AnimClip)) /
                            sizeof(AnimTrack)];
        } else {
            bones[i].sibling = NULL;
        }

        VEC4_COPY(bones[i].local_pos, bank->tracks[bank->active_slot][i].keyframes->pos);
        VEC4_COPY(bones[i].rot, bank->tracks[bank->active_slot][i].keyframes->rot);
        VEC4_COPY(bones[i].scale, bank->tracks[bank->active_slot][i].keyframes->scale);
        cursor.byte += bank->tracks[bank->active_slot][i].keyframe_count * sizeof(AnimKeyframe);
        bones[i].unk_7A = model->anim_bank->tracks[bank->active_slot][i].unk_06;
    }

    if (model->render_flags & 0x4000) {
        for (i = 0; i < model->mesh_count; i++) {
            if (model->op2_extra[i].resolved == 0) {
                for (j = 0; j < model->part_count; j++) {
                    track = bank->tracks[bank->active_slot];
                    part = track[j].part_index;
                    if (part != 0xFFFF && part == model->op2_extra[i].part_id) {
                        model->op2_extra[i].resolved = 1;
                        model->op2_extra[i].part_id = track[j].unk_06;
                        break;
                    }
                }
            }
        }
    }

    return cursor.byte;
}

u8 *ModelAnim_BindClipToNewBank(u8 *data, ModelInstance *model, u8 **arena) {
    AnimBank *bank;
    AnimClipCursor cursor;
    AnimTrack *track;
    AnimKeyframeAddr keys;
    Bone *bones;
    s32 i;
    s32 j;
    u8 *tail;
    void *raw;
    s32 misalign;
    u16 part;

    tail = *arena;
    misalign = (u32)tail & 0xF;
    if (misalign != 0) {
        *arena = tail + (0x10 - misalign);
    }

    raw = *arena;
    *arena += sizeof(AnimBank);
    model->anim_bank = raw;
    Memory_ZeroWords(raw, sizeof(AnimBank) / 4);
    bank = model->anim_bank;
    bank->frame_timer = 0;
    bank->active_slot = bank->clip_count++;
    model->render_flags |= 1;
    cursor.byte = data;
    bank->clips[bank->active_slot] = cursor.clip;
    cursor.byte += sizeof(AnimClip);
    model->part_count = bank->clips[bank->active_slot]->part_count;
    *arena = Model_AllocPartNodes(*arena, model);
    bank->tracks[bank->active_slot] = cursor.track;
    cursor.byte += model->part_count * sizeof(AnimTrack);
    for (i = 0; i < model->part_count; i++) {
        bones = model->bones;
        bones[i].keyframe_idx = 0;
        keys.ptr = bank->tracks[bank->active_slot][i].keyframes;
        if (keys.ptr != NULL) {
            keys.offset = (u32)data + keys.offset;
            bank->tracks[bank->active_slot][i].keyframes = keys.ptr;
        }

        if (bank->tracks[bank->active_slot][i].child_offset != 0) {
            bones[i].child =
                    &bones[(bank->tracks[bank->active_slot][i].child_offset - sizeof(AnimClip)) /
                            sizeof(AnimTrack)];
        } else {
            bones[i].child = NULL;
        }

        if (bank->tracks[bank->active_slot][i].sibling_offset != 0) {
            bones[i].sibling =
                    &bones[(bank->tracks[bank->active_slot][i].sibling_offset - sizeof(AnimClip)) /
                            sizeof(AnimTrack)];
        } else {
            bones[i].sibling = NULL;
        }

        VEC4_COPY(bones[i].local_pos, bank->tracks[bank->active_slot][i].keyframes->pos);
        VEC4_COPY(bones[i].rot, bank->tracks[bank->active_slot][i].keyframes->rot);
        VEC4_COPY(bones[i].scale, bank->tracks[bank->active_slot][i].keyframes->scale);
        cursor.byte += bank->tracks[bank->active_slot][i].keyframe_count * sizeof(AnimKeyframe);
        bones[i].unk_7A = model->anim_bank->tracks[bank->active_slot][i].unk_06;
    }

    for (i = 0; i < model->mesh_count; i++) {
        if (model->op2_extra[i].resolved == 0) {
            for (j = 0; j < model->part_count; j++) {
                track = bank->tracks[bank->active_slot];
                part = track[j].part_index;
                if (part != 0xFFFF && part == model->op2_extra[i].part_id) {
                    model->op2_extra[i].resolved = 1;
                    model->op2_extra[i].part_id = track[j].unk_06;
                    break;
                }
            }
        }
    }

    return cursor.byte;
}
