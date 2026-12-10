/* Ring spell action handlers, target steering, and arc spawn helpers. */
#ifndef ER_RING_RING_ACT_H
#define ER_RING_RING_ACT_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "actor.h"
#include "game/math.h"

typedef struct {
    u32 pad_00;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} RingActSteerPoint;

typedef struct {
    u8 pad_00[0x1A0];
    s32 aura_timer;
} RingActRenderView;

typedef void (*RingActStateFunc)(Spell *spell);

extern f32 sin_cos_table[];
extern s32 D_001FF530[];
extern s16 D_001FF8B8[];
extern RingActStateFunc D_0034C2F0[];
extern RingActStateFunc D_0034C300[];

extern Spell *menu_spell_find_matching_slot(Spell *spell);
void ring_act_aura_init(Spell *spell);
void ring_act_aura_hold(Spell *spell);
void ring_act_bind_update(Spell *spell);
void ring_act_bind_fade(Spell *spell);
void ring_act_hide_target(Spell *spell);
void ring_act_release_target(Spell *spell);
void ring_act_seal_init(Spell *spell);
void ring_act_seal_update(Spell *spell);
void ring_act_seal_hold(Spell *spell);
void ring_act_seal_fade(Spell *spell);
void ring_act_set_xy_velocity(Spell *spell);
void ring_act_steer_target(Spell *spell, RingActSteerPoint *point);
s32 ring_act_check_target_timeout(Spell *spell);
void ring_act_spawn_random_arc(Spell *spell, f32 radius);
void func_001AB1C8(Spell *spell, u32 timer);
void func_0019D090(Spell *spell, f32 *pos, f32 *dst_pos, f32 radius);
#endif
