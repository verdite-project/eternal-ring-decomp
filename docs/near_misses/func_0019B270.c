/*
 * func_0019B270 (0x19B270): near 10 of 232.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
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
#include "game/sound.h"

void func_0019B270(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 zero;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    func_0017C738(spell, 2, 1.0f);
    sound_ops_a_play_se_3d(0x208, 0x370040, spell->pos, 2560.0f);
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[2] = 96.0f;
    effect_particle_extra.color[1] = 96.0f;
    color.vec[0] = 192.0f;
    color.vec[2] = 144.0f;
    color.vec[1] = 144.0f;
    for (i = 0; i < 16; i++) {
        scale.vec[0] = scale.vec[1] = scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f + 0.1f;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
        rot[2] = (f32)i * 6.2831855f * 0.0625f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, &scale, &color);
    }

    effect_particle_extra.unk_10 = 0.0f;
    zero = effect_particle_extra.unk_10;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;
    rot[2] = zero;
    color.vec[1] = color.vec[0] = 64.0f;
    rot[1] = zero;
    rot[0] = zero;
    scale.vec[0] = zero;
    color.vec[2] = 96.0f;
    rot[3] = 1.0f;
    scale.vec[1] = 2.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
}
