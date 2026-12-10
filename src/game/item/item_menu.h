/* Spell projectile movement, damage calculation, and slot lookup helpers. */
#ifndef ER_ITEM_ITEM_MENU_H
#define ER_ITEM_ITEM_MENU_H

#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} MenuSplitWord;

typedef struct {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} MenuColorEntry;

extern f32 sin_cos_table[];
extern MenuColorEntry D_0034BFB0[];
#endif
