/* Draft for spell_bank.c. Five of 188 words differ in the second burst. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_0019DD48(Spell *spell) {
    f32 unused[4]; /* The identity vector is initialized but never read. */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 *pos;
    s32 n;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer < 46) {
        effect_particle_extra.unk_00 = 128.0f;
        effect_particle_params.life = 60;
        effect_particle_params.unk_08 = 40;
        effect_particle_params.unk_0C = 40;
        Particle_SetSpawnControlInline(0);
        pos = spell->pos;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_0C = PI / 32.0f;
        effect_particle_extra.unk_10 = -10.0f;
        effect_particle_extra.color[0] = -0.2f;
        effect_particle_extra.color[1] = -10.0f;
        effect_particle_extra.color[2] = 0.0f;
        size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x22, 0x29, pos, rot, &size, &color);
        if ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) > 0.3f) {
            return;
        }

        {
            /* Keep the lifetime store after the read of the top control byte. */
            volatile ParticleParams *params = &effect_particle_params;
            /* A plain byte read moves the angular spread constant above rand. */
            const volatile u8 *top = &PARTICLE_CTRL_BYTE(&effect_particle_params, 3);

            effect_particle_params.ctrl = 0;
            PARTICLE_CTRL_BITS(&effect_particle_params)->top = *top;
            params->life = 45;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.unk_0C = 30;
        }
        n = rand() % 3;
        effect_particle_extra.unk_00 = size.vec[0] * 0.5f * 20.0f;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_10 = -5.0f;
        effect_particle_extra.unk_0C = PI / 8.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[0] = -0.1f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.unk_10 = (n + 5) * 1000;
        effect_particle_params.unk_14 = effect_particle_params.unk_10 >> 2;
        rot[0] = HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x1F, 0x2A, pos, rot, &size, &color);
    }
}
