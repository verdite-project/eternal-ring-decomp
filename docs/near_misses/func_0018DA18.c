/*
 * func_0018DA18 (0x18DA18): near 360 of 471.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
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
#include "sdk/string.h"

void func_0018DA18(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    f32 zero;
    s32 step;
    s32 i;
    s32 angle;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    step = effect_spell_state_funcs[1](spell);
    if (step == 1) {
        spell->timer = step;
        return;
    }

    func_0017C738(spell, 2, 0.9f);
    if (game_frame_counter % 12 == 0) {
        sound_ops_a_play_se_3d(0x20D, 0x440050, spell->pos, 2560.0f);
        effect_particle_extra.unk_00 = 1.0f / 3.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 0, 1.5f);
        scale.vec[1] = 0.0f;
        scale.vec[0] = scale.vec[2] = 0.35f;
        Particle_Spawn(0x3A, 0x1F, spell->pos, rot, &scale, &color);
        effect_particle_params.life = 0x18;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 0.25f;
        effect_particle_extra.unk_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 8, 1.5f);
        scale.vec[1] = 0.0f;
        scale.vec[0] = scale.vec[2] = 0.45f;
        Particle_Spawn(0x3A, 0x1F, spell->pos, rot, &scale, &color);
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 8;
        effect_particle_params.unk_0C = 999999;
        effect_particle_params.unk_08 = 0;
        for (i = 0; i < 4; i++) {
            rot[0] = 1.2f;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 6.0f;
            rot[2] = 0.0f;
            rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sinf(rot[1]) * 32.0f;
            pos[2] -= cosf(rot[1]) * 32.0f;
            size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 1.0f;
            color.vec[2] = color.vec[1] = color.vec[0] = 128.0f;
            effect_particle_extra.color[0] = 0.0f;
            effect_particle_extra.color[1] = effect_particle_extra.color[2] = 128.0f / (f32)effect_particle_params.life;
            scale.vec[2] = scale.vec[1] = scale.vec[0] = size;
            effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
            Particle_Spawn(0x56, 0x20, pos, rot, &scale, &color);
        }

        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = -0.1f;
        rot[0] = HALF_PI;
        rot[1] = rot[2] = effect_particle_extra.unk_08;
        for (i = 0; i < 8; i++) {
            angle = rand() % 4096;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sin_cos_table[angle] * 32.0f;
            pos[2] -= sin_cos_table[angle + 0x400] * 32.0f;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f + 12.0f;
            size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 1.0f;
            color.vec[2] = color.vec[1] = color.vec[0] = 128.0f;
            effect_particle_extra.color[0] = 0.0f;
            effect_particle_extra.color[1] = effect_particle_extra.color[2] = 128.0f / (f32)effect_particle_params.life;
            scale.vec[2] = scale.vec[1] = scale.vec[0] = size;
            effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
            Particle_Spawn(2, 0x20, pos, rot, &scale, &color);
        }

        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        scale.vec[1] = 3.0f;
        rot[0] = HALF_PI;
        effect_particle_extra.unk_0C = effect_particle_extra.unk_08 = effect_particle_extra.unk_04 = 0.0f;
        scale.vec[0] = 0.0f;
        rot[2] = 0.0f;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 0.3f);
        Particle_Spawn(0x3B, 0x12, spell->pos, rot, &scale, &color);
    }

    if (!(game_frame_counter & 0x1F)) {
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_params.life = 0x40;
        zero = effect_particle_extra.unk_10;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) = 4;
        effect_particle_params.fade = 0xC;
        effect_particle_extra.color[0] = 32.0f;
        scale.vec[1] = 8.0f;
        effect_particle_extra.color[2] = 32.0f;
        effect_particle_extra.color[1] = 32.0f;
        color.vec[2] = zero;
        color.vec[1] = zero;
        color.vec[0] = zero;
        scale.vec[0] = zero;
        Vector_Copy(pos, spell->pos);
        pos[0] -= 128.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f;
        pos[1] -= (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f + 128.0f;
        pos[2] -= 128.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f;
        menu_spell_get_palette_color(color.vec, 4, zero);
        Particle_Spawn(0xC, 0x10, pos, spell->rot, &scale, &color);
    }
}
