/* Spell emitter state dispatcher and flight particle spawner (0x001B4DF8, 0x001B4ED0). */
#ifndef ER_UI_UI_W32_H_H
#define ER_UI_UI_W32_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"

typedef struct {
    u32 pad_0 : 18;
    u32 flag_18 : 1;
} UiW32HParticleFlags;

extern SpellStateFunc D_0034C838[];
extern const Vec4 D_00356020;
extern const Vec4 D_00356030;

extern void effect_w33_c_find_spell_target(void);
void ui_w32_h_spell_update(Spell *spell);
void ui_w32_h_spell_fly(Spell *spell);
#endif
