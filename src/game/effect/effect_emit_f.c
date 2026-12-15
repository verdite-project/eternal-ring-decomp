/* Orb A emitter dispatcher, flight, and burst (0x001812C8 - 0x00181577). */
#include "common.h"
#include "effect/effect_emit_f.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_f_orb_a_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C100[spell->state](spell);
}

void effect_emit_f_orb_a_fly(Spell *spell) {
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
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (Spell_CheckHits(spell, 2, 0.5f) != 0) {
        spell->timer = 2;
        spell->state = 2;
    } else {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        Particle_Spawn(0xE, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 0;
        if (spell->timer == 1) {
            spell->timer = 2;
            spell->state = 1;
        }
    }
}

void effect_emit_f_orb_a_burst(Spell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    Vec4 scale;
    Vec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355C30;
    effect_w29_b_set_spell_faction(spell, 0);
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 2.0f);
    scale.vec[1] = 2.0f;
    effect_particle_extra.unk_10 = PI / 16.0f;
    scale.vec[0] = 0.0f;
    Particle_Spawn(0xD, 0x10, spell->pos, rot_vec, scale.vec, color.vec);
}
