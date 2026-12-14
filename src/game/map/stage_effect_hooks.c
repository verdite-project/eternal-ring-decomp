#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/string.h"

const Vec4 D_003543D0 = { { 0.0f, 32.0f, 0.0f, 1.0f } };
const Vec4 D_003543E0 = { { 48.0f, 48.0f, 48.0f, 128.0f } };
/* func_00127868: the orb models' scale, their rotation, and the six orbs' home positions */
const Vec4 D_003543F0 = { { 0.34f, 0.34f, 0.34f, 1.0f } };
const Vec4 D_00354400 = { { -1.2f, 0.0f, 0.0f, 1.0f } };

const Vec4 D_00354410[6] = {
    { { -40.0f, -155.038f, 315.668f, 1.0f } },
    { { -80.0f, -140.45f, 275.668f, 1.0f } },
    { { -40.0f, -125.856f, 235.668f, 1.0f } },
    { { 40.0f, -155.038f, 315.668f, 1.0f } },
    { { 80.0f, -140.45f, 275.668f, 1.0f } },
    { { 40.0f, -125.856f, 235.668f, 1.0f } },
};

void func_001276B0(void) {
    Vec4 pos = D_003543D0;
    sceVu0FVECTOR rot;
    Vec4 scale;
    Vec4 color;
    /* never read; gives retail's frame size */
    u8 unused[0x10];

    (void)unused;
    /* retail fills the scale and colour but spawns without them */
    (void)&scale;
    (void)&color;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00354390;
    color = D_003543E0;
    pos.vec[0] = -1850.0f;
    pos.vec[1] = -1555.0f;
    pos.vec[2] = 2600.0f;
    rot[1] = -1.5f;
    effect_particle_extra.unk_00 = 256.0f;
    effect_particle_params.life = 3;
    effect_particle_params.unk_08 = -750;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    effect_particle_params.fade = 1;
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

void Texture_LoadAltTableTm2(s32 index) {
    u8 *base;
    u8 *cursor;
    void *raw;
    TextureTableEntry *entry;
    TextureChunkAddr chunk;

    cursor = memory_arena->alt_tex_table;
    base = cursor;
    cursor += sizeof(TextureTableHeader);
    raw = cursor;
    entry = raw;
    chunk.addr = (u32)base + entry[index - 1].offset;
    raw = chunk.ptr;
    Texture_LoadTm2(raw);
}

INCLUDE_ASM(func_00127868);
