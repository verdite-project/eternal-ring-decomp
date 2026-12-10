#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void SnareSpell_SpawnLockSparks(f32 *pos) {
    f32 at[4]; /* retail clears this vector and never uses it */
    f32 rot[4];
    Vec4 scale;
    f32 color[4];
    f32 size;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    memset(color, 0, sizeof(color));
    color[3] = 128.0f;
    for (i = 0; i < 4; i++) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0xF;
        effect_particle_params.unk_08 = pos[1];
        effect_particle_params.ctrl = 0;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 5.0f;
        effect_particle_extra.unk_00 = size;
        effect_particle_extra.unk_04 = size / -30.0f;
        effect_particle_extra.unk_08 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI / 64.0f;
        effect_particle_extra.unk_10 = 25.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color, 4, 1.0f);
        scale.vec[0] = 1.5f;
        scale.vec[1] = 4.5f;
        rot[0] = rot[2] = 0.0f;
        rot[1] = PI - (f32)i * (2 * PI) / 4.0f;
        Particle_Spawn(0xC, 0x2C, pos, rot, scale.vec, color);
    }
}

void SnareSpell_SpawnLockBurst(Spell *spell) {
    f32 pos[4];
    f32 at[4];
    f32 front[4];
    f32 rot[4];
    Vec4 scale;
    f32 color[4];
    f32 size;
    f32 h;
    s32 yaw;
    s32 pitch;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(front, 0, sizeof(front));
    front[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    memset(color, 0, sizeof(color));
    color[3] = 128.0f;
    ring_cast_c_calc_front_pos(spell, front);
    for (i = 0; i < 16; i++) {
        effect_particle_params.unk_0C = (s32)spell->pos[1] + 20.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.unk_08 = 0xC;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        effect_particle_extra.unk_00 = 32.0f;
        rot[0] = 3 * PI / 8 - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8);
        rot[1] = (f32)i * (2 * PI) * 0.0625f;
        rot[1] -= (rot[1] > PI) ? 2 * PI : ((rot[1] < -PI) ? -2 * PI : 0.0f);
        yaw = (s32)(rot[1] * 4096.0f / (2 * PI)) & 0xFFF;
        pitch = (s32)(rot[0] * 4096.0f / (2 * PI)) & 0xFFF;
        size = effect_particle_extra.unk_00 * (f32)effect_particle_params.unk_08;
        at[0] = front[0] - sin_cos_table[i * 0x100] * 224.0f;
        at[1] = front[1] + 16.0f;
        at[2] = front[2] - sin_cos_table[i * 0x100 + 0x400] * 224.0f;
        scale.vec[0] = scale.vec[1] = 4.0f;
        scale.vec[2] = 3.0f;
        h = size * sin_cos_table[pitch + 0x400];
        pos[0] = at[0] + h * sin_cos_table[yaw];
        pos[1] = at[1] + size * sin_cos_table[pitch];
        pos[2] = at[2] + h * sin_cos_table[yaw + 0x400];
        color[0] = color[1] = color[2] = 128.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 0.0f;
        Particle_Spawn(0x97, 0x39, pos, rot, scale.vec, color);
        SnareSpell_SpawnLockSparks(at);
    }
}
