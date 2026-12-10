#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void BurstEmitter_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0x10;
    effect_particle_params.unk_08 = 0;
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355CC0;
    effect_particle_params.unk_0C = spell->state;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 5.0f + 4.0f;
    effect_particle_extra.color[1] = effect_particle_extra.color[2] =
            effect_particle_extra.color[0] = 0.0f;
    effect_particle_extra.unk_10 = 0.05f;
    Vector_Copy(rot, spell->rot);
    rot[1] = rot[2] = 0.0f;
    for (i = 0; i < 4; i++) {
        rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        scale.vec[1] = scale.vec[2] = scale.vec[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) + 0.5f;
        Particle_Spawn(0xA, 0x20, spell->pos, rot, scale.vec, color.vec);
    }

    effect_particle_params.life = 8;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 128.0f;
    pos[1] = spell->state;
    pos[0] = spell->pos[0];
    pos[2] = spell->pos[2];
    rot[0] = HALF_PI;
    rot[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
    scale.vec[0] = rot[2] = 0.0f;
    scale.vec[1] = 16.0f;
    Particle_Spawn(0x1A, 0x12, pos, rot, scale.vec, color.vec);
}
