/* Player target spell initialization (0x00194440 - 0x001944E7). */
#ifndef ER_PLAYER_PLAYER_W38_F_H
#define ER_PLAYER_PLAYER_W38_F_H

#include "common.h"
#include "actor.h"

typedef struct {
    u16 active; /* 0x00 */
    u16 pad_02; /* 0x02 */
    u32 timer; /* 0x04 */
    u8 pad_08[0x0C]; /* 0x08 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    u32 pad_1C; /* 0x1C */
    ActorCtrl *target; /* 0x20 */
    u8 pad_24[0x54]; /* 0x24 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) PlayerW38FSpell;

extern ActorCtrl *func_0017C500(f32 *out_dist);
extern void effect_w29_b_max_actor_mark(ActorCtrl *actor_slot, s32 value);
extern PlayerW38FSpell *menu_spell_find_matching_slot(PlayerW38FSpell *spell);
extern s32 player_w33_d_snap_to_target_center(PlayerW38FSpell *spell);
void player_w38_f_target_spell_init(PlayerW38FSpell *spell);
#endif
