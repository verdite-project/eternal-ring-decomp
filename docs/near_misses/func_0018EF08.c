/*
 * func_0018EF08 (0x18EF08): near 6 of 154.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void func_0018EE70(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->timer = 0x42;
        spell->max_timer = 0x42;
        spell->state = 1;
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x218, 0x3C006C, spell->pos, 2560.0f);
    }
}

void func_0018EF08(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (effect_spell_state_funcs[1](spell) == 1) {
        spell->timer = 1;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    } else {
        func_0017C738(spell, 2, 0.9f);
        if (spell->timer % 5 == 0) {
            effect_particle_params.life = 0x14;
            rot[1] = spell->rot[1];
            effect_particle_params.fade = 0xA;
            effect_particle_extra.unk_00 = 4.0f;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_04 = 3.0f;
            effect_particle_extra.unk_08 = rot[0] = rot[2] = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.25f);
            menu_spell_get_palette_color(color.vec, 2, 0.25f);
            Particle_Spawn(0x24, 0xB, spell->pos, rot, &scale, &color);
            effect_particle_extra.unk_00 = 0.5f;
            effect_particle_extra.unk_04 = 6.0f;
            effect_particle_extra.unk_08 = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 2, 0.0f);
            menu_spell_get_palette_color(color.vec, 2, 1.5f);
            Particle_Spawn(0x24, 0xB, spell->pos, rot, &scale, &color);
        }

        if (spell->timer == 1) {
            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        }
    }
}
