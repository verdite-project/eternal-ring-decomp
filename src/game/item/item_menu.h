/* Spell projectile movement, damage calculation, and slot lookup helpers. */
#ifndef ER_ITEM_ITEM_MENU_H
#define ER_ITEM_ITEM_MENU_H

#include "common.h"
#include "actor.h"
#include "game_work.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} MenuSplitWord;

typedef struct {
    s16 damage;
    u16 event_flags;
    u8 pad_04[0x2C];
} MenuDamageResult;

typedef struct {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} MenuColorEntry;

extern GameWork game_work_state;
extern f32 sin_cos_table[];
extern u8 spell_damage_attacker_buf[];
extern u8 D_00202A50[];
extern MenuDamageResult craft_preview_result;
extern MenuColorEntry D_0034BFB0[];
#endif
