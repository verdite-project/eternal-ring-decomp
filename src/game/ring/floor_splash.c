#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_EmitFloorSplash(f32 *center) {
    f32 pos[4];
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 floor_y;
    s32 angle;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    effect_particle_params.life = 0x28;
    size = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 0xF;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    if (effect_w29_b_check_floor(center, &floor_y)) {
        effect_particle_params.unk_0C = (s32)floor_y;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    effect_particle_extra.unk_10 = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.025f);
    for (i = 0; i < 16; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f) + (PI / 4.0f);
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = 0.0f;
        angle = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
        Vector_Copy(pos, center);
        pos[0] -= sin_cos_table[angle] * 16.0f;
        pos[2] -= sin_cos_table[angle + 0x400] * 16.0f;
        Particle_Spawn(0x57, 0x20, pos, rot, size.vec, color.vec);
    }
}
