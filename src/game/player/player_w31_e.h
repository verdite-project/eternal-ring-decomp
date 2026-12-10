/* Player screen flash and homing spell initialization helpers. */
#ifndef ER_PLAYER_PLAYER_W31_E_H
#define ER_PLAYER_PLAYER_W31_E_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x198]; /* 0x000 */
    s32 screen_fx_timer; /* 0x198 */
} PlayerW31ERenderWork;

extern PlayerW31ERenderWork player_render_work;

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern Spell *func_00193020(Spell *self, s32 team);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 faction);
extern Spell *menu_spell_find_matching_slot(Spell *spell);
void player_w31_e_screen_flash_init(Spell *spell);
void player_w31_e_homing_spell_init(Spell *spell);
#endif
