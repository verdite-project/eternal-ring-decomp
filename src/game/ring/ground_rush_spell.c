#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/core.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void GroundRushSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x83;
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F7, 0x3C006C, spell->pos, 2560.0f);
        spell->max_timer = spell->timer;
    }
}

void GroundRushSpell_Run(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 idx;
    s32 hit;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    if (effect_spell_state_funcs[1](spell) == 1) {
        spell->timer = 1;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);

        return;
    }

    hit = func_0017C738(spell, 2, 1.2f);
    if (hit != 0) {
        switch (hit) {
        case 1:
        case 0x200:
            spell->timer = 2;
            spell->state = 2;
            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            break;
        case 0x100:
            spell->timer = 1;
            Sound_StopOrFadeSeSlot(spell->se_slot, 0);

            return;
        }
    }

    if (!(game_frame_counter & 7)) {
        effect_particle_params.fade = 8;
        effect_particle_extra.unk_00 = 100.0f;
        effect_particle_params.life = 8;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f) + (HALF_PI - PI / 16.0f);
        rot[1] = spell->rot[1] - PI / 4.0f + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        pos[0] = spell->pos[0] + (25.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f);
        pos[1] = spell->pos[1] + (25.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f);
        pos[2] = spell->pos[2] + (25.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f);
        rand();
        effect_particle_params.ctrl = 0;
        scale.vec[2] = scale.vec[1] = scale.vec[0] = 1.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        Particle_Spawn(0x60, 0x33, pos, rot, &scale, &color);
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 0x20;
        effect_particle_params.fade = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.0f;
        rot[0] = rot[2] = 0.0f;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x5C, 0xA, pos, rot, &scale, &color);
        effect_particle_params.life = 0x1E;
        effect_particle_params.unk_08 = spell->pos[1];
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 1.0f;
        effect_particle_extra.unk_04 = -1.0f / 30.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_10 = 25.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = 2.0f;
        scale.vec[1] = 1.5f;
        for (i = 0; i < 3; i++) {
            rot[0] = 0.0f;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            idx = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sin_cos_table[idx] * 32.0f;
            pos[2] -= sin_cos_table[idx + 0x400] * 32.0f;
            Particle_Spawn(0xC, 0x2C, pos, rot, &scale, &color);
        }
    }
}

void GroundRushSpell_Burst(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    s32 i;
    s32 r;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    sound_ops_a_play_se_3d(0x1FF, 0x3C006C, spell->pos, 2560.0f);
    for (i = 0; i < 4; i++) {
        s32 n = rand() % 32 + 0x30;

        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[0] = 0.0f;
        effect_particle_params.life = n;
        effect_particle_params.fade = n - 4;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0 + 6.0;
        Vector_Copy(pos, spell->pos);
        pos[0] -= 96.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f;
        pos[1] -= (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 64.0;
        pos[2] -= 96.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f;
        menu_spell_get_palette_color(color.vec, 4, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4,
                (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f + 0.5f);
        rot[2] = 0.0f;
        rot[1] = 0.0f;
        rot[0] = 0.0f;
        Particle_Spawn(0xC, 0x10, pos, rot, &scale, &color);
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.unk_0C = spell->pos[1];
    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0xF;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    effect_particle_params.unk_08 = 0;
    for (i = 0; i < 8; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f;
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4.0f) + PI / 8.0f;
        rot[1] = spell->rot[1] - PI / 4.0f + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        pos[0] = spell->pos[0] + (32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        pos[1] = spell->pos[1] - 25.0f;
        pos[2] = spell->pos[2] + (32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        r = rand() % 2;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 1.5f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 0.0f;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[2] = scale.vec[1] = scale.vec[0] = size;
        Particle_Spawn(r + 0x66, 0x21, pos, rot, &scale, &color);
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 8;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_params.unk_0C = spell->pos[1];
    effect_particle_extra.unk_10 = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 0.75f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.02f);
    for (i = 0; i < 20; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 6.0f;
        pos[0] = spell->pos[0] + (32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        pos[1] = spell->pos[1] - 25.0f;
        pos[2] = spell->pos[2] + (32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4.0f) + PI / 8.0f;
        rot[1] = spell->rot[1] - PI / 4.0f + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[2] = 0.0f;
        Particle_Spawn(0x57, 0x20, spell->pos, rot, &scale, &color);
    }
}
