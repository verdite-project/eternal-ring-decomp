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

INCLUDE_ASM(func_00112E18);
