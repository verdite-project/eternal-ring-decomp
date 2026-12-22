#include "common.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void func_00189200(Spell *spell) {
    Vec4 scale;
    Vec4 color;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x12C) {
        LobSpell_AimArc(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    switch (effect_spell_state_funcs[2](spell)) {
    case 1:
        spell->timer = 1;
        break;
    case 2:
        spell->state = 2;
        spell->timer = 2;
        break;
    case 0:
    default:
        if (Spell_CheckHits(spell, 2, 1.0f) != 0) {
            spell->state = 1;
            sound_ops_a_play_se_3d(0x1771, 0x3C007F, spell->pos, 2560.0f);
            spell->timer = 2;
        } else {
            effect_particle_params.ctrl = 0;
            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 0x10;
            effect_particle_extra.unk_04 = 0.0f;
            effect_particle_extra.unk_08 = 0.0f;
            effect_particle_extra.unk_0C = 0.0f;
            Particle_Spawn(0x33, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        }

        break;
    }
}
