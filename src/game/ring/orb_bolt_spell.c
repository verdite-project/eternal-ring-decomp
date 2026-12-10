/* The orb bolt spell's (spell 8) impact: state 2 of D_0034C100, entered when its flight hits. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void OrbBoltSpell_Impact(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355C30;
    effect_w29_b_set_spell_faction(spell, 0);
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 2;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 7.2f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, scale.vec, color.vec);
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_params.life = 0xF;
    effect_particle_params.fade = 5;
    effect_particle_extra.unk_00 = 10.0f;
    effect_particle_extra.color[0] = 127.0f;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[1] = 127.0f;
    effect_particle_extra.color[2] = 96.0f;
    alpha = effect_particle_extra.unk_04;
    rot[1] = alpha;
    rot[0] = alpha;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = rot[3] = 1.0f;
    color.vec[0] = 48.0f;
    color.vec[1] = 48.0f;
    color.vec[2] = 32.0f;
    color.vec[3] = 128.0f;
    for (i = 0; i < 6; i++) {
        rot[2] = ((f32)i / 6.0f + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5235988f) *
                         6.2831855f +
                 -1.5707964f;
        Particle_Spawn(0x21, 0xC, spell->pos, rot, scale.vec, color.vec);
    }
}
