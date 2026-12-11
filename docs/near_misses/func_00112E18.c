/*
 * func_00112E18 (0x112E18): near 135 of 187.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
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
    misalign = (u32)tail & 0xF;
    if (misalign != 0) {
        memory_arena->tail_base = tail + (0x10 - misalign);
    }

    raw = memory_arena->tail_base;
    model->anim_bank = raw;
    Memory_ZeroWords(raw, 0x44);
    memory_arena->tail_base += 0x110;
    for (i = 0; i < header->clip_count; i++) {
        cursor = ModelAnim_BindClip(cursor, model, relocate);
    }

    return cursor;
}

u8 *func_00112E18(u8 *data, ModelInstance *model) {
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
    model->part_count = bank->clips[bank->active_slot]->part_count;
    model->bones = D_002045F0;
    bank->tracks[bank->active_slot] = cursor.track;
    cursor.byte += model->part_count * sizeof(AnimTrack);
    for (i = 0; i < model->part_count; i++) {
        bone = &D_002045F0[i];
        bone->keyframe_idx = 0;
        keys.ptr = bank->tracks[bank->active_slot][i].keyframes;
        if (keys.ptr != NULL) {
            keys.offset = (u32)data + keys.offset;
            bank->tracks[bank->active_slot][i].keyframes = keys.ptr;
            VEC4_COPY(bone->local_pos, bank->tracks[bank->active_slot][i].keyframes->pos);
            VEC4_COPY(bone->rot, bank->tracks[bank->active_slot][i].keyframes->rot);
            VEC4_COPY(bone->scale, bank->tracks[bank->active_slot][i].keyframes->scale);
        }

        if (bank->tracks[bank->active_slot][i].child_offset != 0) {
            bone->child = &D_002045F0[(bank->tracks[bank->active_slot][i].child_offset - sizeof(AnimClip)) / sizeof(AnimTrack)];
            bank->tracks[bank->active_slot][i].child_offset = (u32)data + bank->tracks[bank->active_slot][i].child_offset;
        }

        if (bank->tracks[bank->active_slot][i].sibling_offset != 0) {
            bone->sibling = &D_002045F0[(bank->tracks[bank->active_slot][i].sibling_offset - sizeof(AnimClip)) / sizeof(AnimTrack)];
            bank->tracks[bank->active_slot][i].sibling_offset = (u32)data + bank->tracks[bank->active_slot][i].sibling_offset;
        }

        cursor.byte += bank->tracks[bank->active_slot][i].keyframe_count * sizeof(AnimKeyframe);
        bone->unk_7A = bank->tracks[bank->active_slot][i].unk_06;
    }

    if (model->render_flags & 0x4000) {
        for (i = 0; i < mesh_count; i++) {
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
