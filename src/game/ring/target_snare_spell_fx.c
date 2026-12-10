#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

INCLUDE_ASM(func_001A7000);
INCLUDE_ASM(func_001A7130);

void TargetSnareSpell_SpawnSpinRing(Spell *spell, f32 scale_a, f32 scale_b) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355F40;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    Vector_Scale(scale.vec, scale.vec, scale_a);
    Vector_Scale(color.vec, color.vec, scale_b);
    Vector_Copy(pos, spell->pos);
    pos[1] -= scale_a * 480.0f * 0.9f + 1024.0f;
    rot[0] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter & 0x1FF) * (2 * PI) / 512.0f;
    rot[2] = 0.0f;
    Particle_Spawn(0x8B, 0xA, pos, rot, scale.vec, color.vec);
}

INCLUDE_ASM(func_001A75D0);
INCLUDE_ASM(func_001A7BD0);
