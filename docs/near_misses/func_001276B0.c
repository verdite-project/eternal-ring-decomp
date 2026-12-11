/*
 * func_001276B0 (0x1276B0): near 17 of 99.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"

void func_001276B0(void) {
    Vec4 pos = D_003543D0;
    sceVu0FVECTOR rot;
    Vec4 scale;
    Vec4 color;
    u8 unused[0x10];

    (void)unused;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00354390;
    color = D_003543E0;
    effect_particle_params.life = 3;
    pos.vec[0] = -1850.0f;
    pos.vec[1] = -1555.0f;
    pos.vec[2] = 2600.0f;
    rot[1] = -1.5f;
    effect_particle_params.unk_08 = -750;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    effect_particle_params.fade = 1;
    effect_particle_extra.unk_00 = 256.0f;
    effect_w29_b_spawn_spell(0x25, pos.vec, rot, 0, 0);
    pos.vec[0] = 400.0f;
    pos.vec[1] = -750.0f;
    pos.vec[2] = 400.0f;
    rot[1] = 0.1f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 1;
    effect_particle_params.unk_08 = 50;
    effect_particle_extra.unk_00 = 768.0f;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    effect_w29_b_spawn_spell(0x25, pos.vec, rot, 0, 0);
    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
}
