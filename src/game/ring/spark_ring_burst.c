#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void SparkRingBurst_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    f32 zero;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    color = D_00355BF0;
    scale = effect_scale_one_vec4;
    effect_particle_params.life = 20;
    effect_particle_params.fade = 10;
    effect_particle_params.ctrl = 0x10;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[2] = 32.0f;
    effect_particle_extra.color[1] = 32.0f;
    color.vec[0] = 192.0f;
    color.vec[2] = 96.0f;
    color.vec[1] = 96.0f;
    for (i = 0; i < 24; i++) {
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.75f + 0.25f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
        effect_particle_extra.unk_04 =
                effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
        rot[2] = (f32)i * TWO_PI * 0.0625f;
        Particle_Spawn(2, 0xC, spell->pos, rot, &scale, &color);
    }

    effect_particle_params.life = 20;
    effect_particle_params.fade = 10;
    effect_particle_params.ctrl = 0x10;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[2] = 96.0f;
    effect_particle_extra.color[1] = 96.0f;
    color.vec[0] = 192.0f;
    color.vec[2] = 144.0f;
    color.vec[1] = 144.0f;
    for (i = 0; i < 8; i++) {
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f + 0.1f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
        effect_particle_extra.unk_04 =
                effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
        rot[2] = (f32)i * TWO_PI * 0.0625f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, &scale, &color);
    }

    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_params.ctrl = 0x10;
    effect_particle_params.life = 20;
    effect_particle_params.fade = 8;
    effect_particle_extra.color[2] = 64.0f;
    effect_particle_extra.color[1] = 64.0f;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 = 4;
    effect_particle_extra.color[0] = 0.0f;
    zero = effect_particle_extra.unk_10;
    color.vec[2] = zero;
    color.vec[1] = zero;
    color.vec[0] = zero;
    rot[2] = zero;
    rot[1] = zero;
    rot[0] = zero;
    rot[3] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 4.0f;
    Particle_Spawn(0xC, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = 0.5f;
    scale.vec[1] = 3.0f;
    Particle_Spawn(0xC, 0x10, spell->pos, rot, &scale, &color);
    effect_particle_params.life = 15;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl = 0x10;
    effect_particle_extra.unk_10 = zero;
    effect_particle_extra.color[0] = 192.0f;
    effect_particle_extra.color[1] = 80.0f;
    effect_particle_extra.color[2] = 64.0f;
    color.vec[0] = 64.0f;
    color.vec[1] = 64.0f;
    color.vec[2] = 32.0f;
    rot[3] = 1.0f;
    scale.vec[1] = 2.5f;
    rot[2] = zero;
    rot[1] = zero;
    rot[0] = zero;
    scale.vec[0] = zero;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[1] = 4.0f;
    scale.vec[0] = zero;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
}
