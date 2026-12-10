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
#include "include_asm.h"

void func_001B34F8(Spell *spell) {
    u32 timer;

    if (spell->timer == 0xA) {
        effect_particle_params.life = SPELL_WORK(spell, SpellWorkSlot)->unk_24;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }
    timer = spell->timer;
    if (timer == 1) {
        sound_ops_a_play_se_3d(0x1775, 0x34007F, spell->pos, 2560.0f);
        spell->state = timer;
        spell->timer = 0xC9;
        spell->max_timer = 0xC9;
    }
}

void func_001B3590(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 1.0f) != 0) {
        spell->timer = 0x3D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x1776, 0x430050, spell->pos, 2560.0f);
        return;
    }
    if (spell->timer >= 0xBF) {
        scale.vec[2] = (f32)(0xC8 - spell->timer) / 10.0f;
    } else {
        scale.vec[2] = 1.0f;
    }
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(color.vec, SPELL_WORK(spell, SpellWorkSlot)->unk_24, 1.5f);
    Vector_Scale(scale.vec, scale.vec, 2.5f);
    Particle_Spawn(0xA1, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

INCLUDE_ASM(func_001B3750);
