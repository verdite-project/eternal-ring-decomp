#include "common.h"
#include "game/ring.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/sound.h"
#include "game/enemy.h"

void func_001AEC70(Spell *spell) {
    Vec4 scale;
    Vec4 color;

    scale = D_00356020;
    color = D_00356030;
    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (Spell_CheckHits(spell, 2, 1.0f) != 0) {
        sound_ops_a_play_se_3d(0x1772, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 1;

        return;
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 0x10;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    Particle_Spawn(0x8D, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void LobSpell_Init(Spell *spell) {
    SPELL_WORK(spell, SpellWorkFall)->move_speed = 25.0f;
    SPELL_WORK(spell, SpellWorkFall)->gravity = 1.0f;
    spell->timer = 0x12C;
    SPELL_WORK(spell, SpellWorkFall)->vel_y = 0.0f;
    spell->active_flag = 1;
}

void LobSpell_Fly(Spell *spell) {
    Vec4 scale;
    Vec4 color;

    scale = D_003560B0;
    color = D_003560C0;
    if (spell->timer == 0x12C) {
        ring_w33_a_set_launch_vel(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    switch (effect_spell_state_funcs[2](spell)) {
    case 0:
    case 1:
        break;
    case 2:
        sound_ops_a_play_se_3d(0x1773, 0x500040, spell->pos, 2560.0f);
        spell->timer = 1;

        return;
    }

    if (Spell_CheckHits(spell, 2, 1.0f) != 0) {
        sound_ops_a_play_se_3d(0x1773, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 1;

        return;
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 0x10;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    Particle_Spawn(0x8E, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}
