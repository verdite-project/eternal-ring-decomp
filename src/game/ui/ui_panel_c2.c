/* Wind blade step and tornado initialization/dispatch (part 2: 0x001B0510 - 0x001B0650). */
#include "common.h"
#include "ui/ui_panel_c.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ui.h"

void ui_panel_c_step_wind_blade(Spell *spell) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;
    f32 drag;
    f32 next_speed;

    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = SPELL_WORK(spell, SpellWorkDrift)->speed;
    drag = SPELL_WORK(spell, SpellWorkDrift)->drag;
    spell->pos[0] -= speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    spell->pos[1] -= speed * sin_cos_table[pitch_idx];
    spell->pos[2] -= speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    if (speed < drag) {
        next_speed = 0.0f;
    } else {
        next_speed = speed - drag;
    }

    SPELL_WORK(spell, SpellWorkDrift)->speed = next_speed;
}

void ui_panel_c_init_tornado(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0xA;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 1;
}

void ui_panel_c_dispatch_tornado(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C790[spell->state](spell);
}
