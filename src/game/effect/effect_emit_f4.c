/* Orb D emitter initializer, dispatcher, and setup (0x001822C0 - 0x001823EF). */
#include "common.h"
#include "effect/effect_emit_f.h"
#include "sdk/string.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_f_orb_d_init(Spell *spell) {
    s32 active;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    active = 1;
    spell->timer = active;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0xC8;
    spell->active_flag = active;
}

void effect_emit_f_orb_d_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C120[spell->state](spell);
}

void effect_emit_f_orb_d_setup(Spell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    Vec4 scale;
    Vec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    spell->state = 1;
    spell->timer = 0xC9;
}
