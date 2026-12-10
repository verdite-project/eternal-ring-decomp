#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"

void RadialBurstSpell_Update(Spell *spell) {
    Vec4 scale;
    Vec4 color;
    s32 i;
    s32 j;

    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    effect_particle_params.ctrl = 0;
    for (i = 0; i < 6; i++) {
        spell->rot[1] = i * TWO_PI / 6.0f + -PI;
        spell->pos[0] = sinf(spell->rot[1]) * 160.0f;
        spell->pos[1] = -100.0f;
        spell->pos[2] = cosf(spell->rot[1]) * 160.0f;
        effect_particle_params.fade = rand() % 6;
        effect_particle_extra.color[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.0f + 1.0f;
        for (j = 0; j < 16; j++) {
            Particle_Spawn(2, 0x2F, spell->pos, spell->rot, scale.vec, color.vec);
        }
    }
}
