#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

u8 *ModelAnim_BindPack(u8 *data, ModelInstance *model, s32 relocate) {
    AnimPackHeader *header;
    void *raw;
    u8 *tail;
    u8 *cursor;
    u32 i;
    s32 misalign;

    cursor = data;
    raw = cursor;
    header = raw;
    cursor += 0x10;
    cursor += header->clip_count << 4;
    tail = memory_arena->tail_base;
    misalign = (uptr)tail & 0xF;
    if (misalign != 0) {
        memory_arena->tail_base = tail + (0x10 - misalign);
    }

    raw = memory_arena->tail_base;
    model->anim_bank = raw;
    Memory_ZeroWords(raw, sizeof(AnimBank) / sizeof(u32));
    memory_arena->tail_base += sizeof(AnimBank);
    for (i = 0; i < header->clip_count; i++) {
        cursor = ModelAnim_BindClip(cursor, model, relocate);
    }

    return cursor;
}

u8 *ModelAnim_BindStaticClip(u8 *data, ModelInstance *model) {
    /* The clip count must be read before the fixed bone buffer is installed. */
    const volatile AnimClip *clip;
    /* A plain store moves the bone pointer ahead of the clip count load. */
    volatile ModelInstance *target;
    u16 parts;
    AnimBank *bank;
    AnimClipCursor cursor;
    AnimTrack *track;
    AnimKeyframeAddr keys;
    Bone *bone;
    s32 i;
    s32 j;
    u32 mesh_count;
    u16 part;

    model->anim_bank->active_slot = model->anim_bank->clip_count;
    model->anim_bank->clip_count++;
    bank = model->anim_bank;
    bank->frame_timer = 0;
    mesh_count = model->part_count;
    model->render_flags |= 1;
    cursor.byte = data;
    bank->clips[bank->active_slot] = cursor.clip;
    cursor.byte += sizeof(AnimClip);
    clip = bank->clips[bank->active_slot];
    parts = clip->part_count;
    target = model;
    target->bones = static_clip_bones;
    model->part_count = parts;
    bank->tracks[bank->active_slot] = cursor.track;
    cursor.byte += model->part_count * sizeof(AnimTrack);
    for (i = 0; i < model->part_count; i++) {
        bone = &static_clip_bones[i];
        bone->keyframe_idx = 0;
        keys.ptr = model->anim_bank->tracks[model->anim_bank->active_slot][i].keyframes;
        if (keys.ptr != NULL) {
            keys.offset = (uptr)data + keys.offset;
            model->anim_bank->tracks[model->anim_bank->active_slot][i].keyframes = keys.ptr;
            VEC4_COPY(bone->local_pos,
                    model->anim_bank->tracks[model->anim_bank->active_slot][i].keyframes->pos);
            VEC4_COPY(bone->rot,
                    model->anim_bank->tracks[model->anim_bank->active_slot][i].keyframes->rot);
            VEC4_COPY(bone->scale,
                    model->anim_bank->tracks[model->anim_bank->active_slot][i].keyframes->scale);
        }

        if (model->anim_bank->tracks[model->anim_bank->active_slot][i].child_offset != 0) {
            bone->child =
                    &static_clip_bones[(model->anim_bank->tracks[model->anim_bank->active_slot][i]
                                                       .child_offset -
                                               sizeof(AnimClip)) /
                                       sizeof(AnimTrack)];
            model->anim_bank->tracks[model->anim_bank->active_slot][i].child_offset =
                    (uptr)data +
                    model->anim_bank->tracks[model->anim_bank->active_slot][i].child_offset;
        }

        if (model->anim_bank->tracks[model->anim_bank->active_slot][i].sibling_offset != 0) {
            bone->sibling =
                    &static_clip_bones[(model->anim_bank->tracks[model->anim_bank->active_slot][i]
                                                       .sibling_offset -
                                               sizeof(AnimClip)) /
                                       sizeof(AnimTrack)];
            model->anim_bank->tracks[model->anim_bank->active_slot][i].sibling_offset =
                    (uptr)data +
                    model->anim_bank->tracks[model->anim_bank->active_slot][i].sibling_offset;
        }

        cursor.byte += model->anim_bank->tracks[model->anim_bank->active_slot][i].keyframe_count *
                       sizeof(AnimKeyframe);
        bone->unk_7A = model->anim_bank->tracks[model->anim_bank->active_slot][i].unk_06;
    }

    if (model->render_flags & 0x4000) {
        for (i = 0; (u32)i < mesh_count; i++) {
            if (model->op2_extra[i].resolved == 0) {
                for (j = 0; j < model->part_count; j++) {
                    track = model->anim_bank->tracks[model->anim_bank->active_slot];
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
