#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/enemy.h"
#include "sdk/string.h"
#include "game/item.h"
#include "game/math.h"

void WhirlSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1FB, 0x2D006C, spell->pos, 2560.0f);
        spell->timer = 0x33;
        spell->max_timer = 0x33;
        spell->state = 1;
    }
}

void WhirlSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355CF0;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 0.8f);
    if (hit != 0) {
        switch (hit) {
        case 1:
        case 0x100:
        case 0x200:
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
            spell->active_flag = 0;
            spell->timer = 2;
            spell->state = 2;
            break;
        }
    } else {
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        Particle_Spawn(0x5E, 0xA, spell->pos, spell->rot, &scale, &color);
        if ((spell->timer & 7) == 0) {
            effect_particle_params.life = 0x10;
            effect_particle_params.fade = 4;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                    effect_particle_extra.unk_0C = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
            menu_spell_get_palette_color(color.vec, 4, 0.0f);
            scale.vec[0] = 2.0f;
            Particle_Spawn(0x5F, 0x12, spell->pos, spell->rot, &scale, &color);
        }
    }
}

void WhirlSpell_TurnBack(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355D00;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x20;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.unk_0C = (s32)floor_y - 25.0f;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    effect_particle_extra.unk_00 = 4.0f;
    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_extra.color[2] = 2.0f;
    effect_particle_extra.color[1] = 2.0f;
    effect_particle_extra.color[0] = 2.0f;
    spell->rot[1] += PI;
    spell->rot[0] = -spell->rot[0];
    spell->rot[1] -= (spell->rot[1] > PI) ? TWO_PI : ((spell->rot[1] < -PI) ? -TWO_PI : 0.0f);
    Particle_Spawn(0x5E, 0x21, spell->pos, spell->rot, &scale, &color);
}
