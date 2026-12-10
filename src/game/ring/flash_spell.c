#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void func_001B8030(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    color = D_003561A0;
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 3;
    scale[1] = 2.5f;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 192.0f;
    effect_particle_params.ctrl = 0;
    rot[2] = rot[1] = rot[0] = 0.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
    scale[0] = 0.0f;
    Particle_Spawn(0x29, 0x12, spell->pos, rot, scale, color.vec);
    scale[0] = 0.0f;
    scale[1] = 5.0f;
    Particle_Spawn(0x29, 0x12, spell->pos, rot, scale, color.vec);
    effect_particle_params.life = 6;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0;
    rot[0] = HALF_PI;
    scale[1] = 2.0f;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_extra.color[1] = effect_particle_extra.color[2] = 192.0f;
    effect_particle_extra.color[0] = 192.0f;
    rot[2] = rot[1] = 0.0f;
    color.vec[1] = color.vec[2] = 128.0f;
    color.vec[0] = 128.0f;
    scale[0] = 0.0f;
    Particle_Spawn(0x9E, 0x12, spell->pos, rot, scale, color.vec);
    effect_w29_b_set_spell_faction(spell, 0);
}
