#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void func_001B75F8(Spell *spell) {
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
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    Particle_Spawn(0x8D, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(
            color.vec, 2, sin_cos_table[(spell->timer & 0x3F) << 6] * 0.2f + 0.5f);
    Particle_Spawn(0x9F, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}
