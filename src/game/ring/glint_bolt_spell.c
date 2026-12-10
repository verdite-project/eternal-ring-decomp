#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void func_001B5338(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->timer = 0xC9;
        spell->state = 1;
        spell->max_timer = 0xC9;
        sound_ops_a_play_se_3d(0x1777, 0x50006C, spell->pos, 2560.0f);
    }
}

void func_001B53D0(Spell *spell) {
    f32 pos[4];
    Vec4 scale;
    Vec4 color;
    f32 size;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    scale = D_00356170;
    color = D_00356030;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 0.3f) != 0) {
        func_001B9C28(spell);
    }

    size = (spell->timer >= 0xAB) ? (f32)(0xC8 - spell->timer) / 30.0f : 1.0f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    Vector_Scale(scale.vec, scale.vec, size);
    menu_spell_get_palette_color(color.vec, 2, 1.0f);
    Particle_Spawn(0x17, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}
