/*
 * func_0018CAD0 (0x18CAD0): near 365 of 418.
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
#include "sdk/stdlib.h"
#include "sdk/string.h"

void func_0018CAD0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 grow;
    s32 life;
    s32 step;
    s32 angle;
    f32 *at;

    (void)&grow;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_w33_c_find_spell_target(spell);
    if (!(spell->timer & 0x1F)) {
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0x190) {
        at = spell->pos;
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, at, 2560.0f);
    } else {
        at = spell->pos;
        if (spell->timer == 1) {
            Sound_StopOrFadeSeSlot(spell->se_slot, 1);
        }
    }

    Vector_Copy(effect_last_spawn_pos, at);
    if (spell->timer >= 0x155 || (SPELL_FLAGS_HI(spell) & 1)) {
        step = effect_spell_state_funcs[1](spell);
        if (step == 1) {
            spell->timer = step;
            return;
        }
    }

    if (spell->timer >= 0x79 && spell->timer < 0x172) {
        func_0017C738(spell, 4, 0.6f);
    }

    if (!(game_frame_counter & 3)) {
        if (spell->timer < 0xF0) {
            life = (spell->timer >> 1) + 1;
        } else {
            life = 0x78;
        }

        angle = (game_frame_counter & 0x7F) * 32;
        effect_particle_extra.unk_00 = scale.vec[0] * 0.5f * 20.0f;
        effect_particle_extra.unk_04 = at[0] - sin_cos_table[angle] * 64.0f;
        effect_particle_params.unk_14 = 0xBB8;
        effect_particle_params.life = life;
        effect_particle_extra.unk_08 = at[2] - sin_cos_table[angle + 0x400] * 64.0f;
        effect_particle_params.unk_08 = 0;
        grow = (f32)life / 10.0f + 1.0f;
        effect_particle_params.unk_0C = 0;
        effect_particle_params.unk_10 = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_0C = PI / 8.0f;
        effect_particle_extra.unk_10 = -4.0f;
        effect_particle_extra.color[0] = -0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x39, 0x2A, at, rot, &scale, &color);
        effect_particle_extra.unk_00 = 24.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = life;
        effect_particle_extra.unk_04 = at[0] - sin_cos_table[angle] * 64.0f;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 1;
        effect_particle_params.unk_0C = 0x1E;
        effect_particle_extra.unk_0C = PI / 8.0f;
        effect_particle_extra.unk_10 = -4.0f;
        effect_particle_extra.color[0] = -0.0f;
        effect_particle_extra.unk_08 = at[2] - sin_cos_table[angle + 0x400] * 64.0f;
        effect_particle_extra.color[2] = 0.0f;
        scale.vec[0] = 2.0f;
        effect_particle_params.unk_08 = 0;
        effect_particle_extra.color[1] = 2.0f;
        scale.vec[2] = 2.0f;
        scale.vec[1] = 2.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(color.vec, 2, 1.0f);
        Particle_Spawn(0x58, 0x29, at, rot, &scale, &color);
    }

    angle = (game_frame_counter & 0x7F) * 32;
    if (!(game_frame_counter & 7)) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[0] = 96.0f;
        rot[2] = 0.0f;
        scale.vec[0] = 1.0f;
        scale.vec[1] = grow;
        color.vec[0] = 96.0f;
        effect_particle_extra.unk_0C = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.color[2] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        color.vec[2] = 96.0f;
        color.vec[1] = 96.0f;
        Vector_Copy(pos, at);
        pos[1] -= 5.0f;
        pos[0] = at[0] - sin_cos_table[angle] * 64.0f;
        pos[2] = at[2] - sin_cos_table[angle + 0x400] * 64.0f;
        Particle_Spawn(0x29, 0x12, pos, rot, &scale, &color);
    }

    if (spell->timer >= 0x3D) {
        effect_particle_params.unk_08 = at[1];
        effect_particle_extra.unk_00 = 10.0f;
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = -1.0f / 3.0f;
        effect_particle_extra.unk_10 = 25.0f;
        effect_particle_extra.color[2] = 80.0f;
        color.vec[1] = 96.0f;
        color.vec[2] = 80.0f;
        scale.vec[1] = 4.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.color[0] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        color.vec[0] = 96.0f;
        scale.vec[0] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[2] = 0.0f;
        pos[1] = at[1];
        pos[0] = at[0] - sin_cos_table[angle] * 64.0f;
        pos[2] = at[2] - sin_cos_table[angle + 0x400] * 64.0f;
        Particle_Spawn(0xC, 0x2C, pos, rot, &scale, &color);
    }
}
