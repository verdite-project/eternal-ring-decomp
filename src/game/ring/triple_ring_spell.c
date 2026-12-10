/* Spell 3: three ring sprites at its position, in the one frame its init gives it. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void TripleRingSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 zero;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    effect_particle_extra.unk_10 = 0.0f;
    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    color.vec[0] = 64.0f;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;
    zero = effect_particle_extra.unk_10;
    rot[2] = zero;
    rot[1] = zero;
    rot[0] = zero;
    color.vec[1] = 64.0f;
    color.vec[2] = 96.0f;
    rot[3] = 1.0f;
    scale.vec[0] = zero;
    scale.vec[1] = 2.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, scale.vec, color.vec);
}
