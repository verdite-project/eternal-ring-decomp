#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void func_001B9AF8(Spell *spell) {
    Particle *orb;
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    orb = SPELL_AS(spell, SpellEffectState)->effect;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_003560D0;
    effect_particle_params.life = 0x3C;
    effect_particle_extra.unk_00 = 0.0f;
    effect_particle_params.fade = 0x14;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.unk_10 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_10 = 0.05f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 96.0f;
    rot[0] = rot[2] = effect_particle_extra.unk_00;
    rot[1] = -HALF_PI;
    Particle_Spawn(0x21, 0x20, orb->pos, rot, scale.vec, color.vec);
}
