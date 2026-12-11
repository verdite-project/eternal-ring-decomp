/*
 * func_001883E8 (0x1883E8): near 5 of 431.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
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

void MarkSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 3;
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

void func_001883E8(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    s32 hit;
    s32 kind;
    f32 zero;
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

    hit = func_0017C738(spell, 2, 0.7f);
    if (hit != 0) {
        target = spell->target;
        switch (hit) {
            case 1:
            case 0x200:
                spell->timer = 0x78;
                spell->state = 2;
                Sound_StopOrFadeSeSlot(spell->se_slot, 0);
                effect_w29_b_max_actor_mark(target, 0x78);
                break;
            case 0x100:
                spell->timer = 1;
                Sound_StopOrFadeSeSlot(spell->se_slot, 0);
                return;
        }
    }

    if ((game_frame_counter & 7) == 0) {
        for (i = 0; i < 5; i++) {
            effect_particle_params.life = 0x10;
            effect_particle_params.unk_0C = spell->pos[1];
            effect_particle_params.fade = 8;
            effect_particle_params.unk_08 = 0x1E;
            effect_particle_extra.unk_00 = 0.0f;
            effect_particle_extra.unk_10 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5f + 0.5f;
            rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4) + PI / 16;
            rot[1] = spell->rot[1] - PI / 4 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
            rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
            pos[0] = spell->pos[0] + (25.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f);
            pos[1] = spell->pos[1] + (25.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f);
            pos[2] = spell->pos[2] + (25.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 50.0f);
            kind = rand() % 2;
            effect_particle_params.ctrl = 0;
            scale.vec[2] = scale.vec[1] = scale.vec[0] = 0.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 128.0f;
            PARTICLE_CTRL_BITS(&effect_particle_params)->top = 0;
            Particle_Spawn(kind + 0x27, 0x1B, pos, rot, scale.vec, color.vec);
        }

        effect_particle_extra.unk_10 = 0.0f;
        zero = effect_particle_extra.unk_10;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0;
        scale.vec[1] = 8.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 32.0f;
        effect_particle_params.life = 0x40;
        color.vec[0] = color.vec[1] = color.vec[2] = zero;
        scale.vec[0] = zero;
        Vector_Copy(pos, spell->pos);
        pos[0] -= 128.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f;
        pos[1] -= (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f + 128.0f;
        pos[2] -= 128.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f;
        menu_spell_get_palette_color(color.vec, 4, zero);
        Particle_Spawn(0xC, 0x10, pos, spell->rot, scale.vec, color.vec);
    }

    if ((game_frame_counter & 1) == 0) {
        effect_particle_params.life = 0x20;
        effect_particle_params.fade = 0x18;
        effect_particle_params.unk_0C = 999999;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 8.0f;
        scale.vec[2] = scale.vec[1] = scale.vec[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f);
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        effect_particle_extra.unk_10 = scale.vec[0] / effect_particle_params.life;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] =
                color.vec[0] / effect_particle_params.life;
        rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4) + PI / 16;
        rot[1] = spell->rot[1] - PI / 4 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        Particle_Spawn(0x21, 0x20, spell->pos, rot, scale.vec, color.vec);
    }
}

void MarkSpell_Hold(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 r;
    s32 kind;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x60) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F6, 0x300040, spell->pos, 2560.0f);
        effect_w29_b_set_spell_faction(spell, 0);
    }

    if ((game_frame_counter & 1) == 0) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[2] = 160.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[0] = 160.0f;
        Vector_Copy(pos, spell->pos);
        pos[0] = spell->pos[0] + (64.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
        pos[1] = spell->pos[1] - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 120.0f;
        pos[2] = spell->pos[2] + (64.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = scale.vec[2] = (rand() & 0xFFFF) * (1.0f / 65536.0f) / 1.5f + 0.1f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Particle_Spawn(0x21, 0x10, pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);
        for (i = 0; i < 6; i++) {
            r = rand() % 32 + 0x30;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.0f;
            scale.vec[0] = 0.0f;
            effect_particle_params.life = r;
            effect_particle_params.fade = r - 4;
            scale.vec[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0 + 6.0;
            Vector_Copy(pos, spell->pos);
            pos[0] -= 96.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f;
            pos[1] -= (rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 64.0;
            pos[2] -= 96.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f;
            menu_spell_get_palette_color(color.vec, 4, 0.0f);
            menu_spell_get_palette_color(effect_particle_extra.color, 4,
                    (rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f + 0.5f);
            rot[0] = rot[1] = rot[2] = 0.0f;
            Particle_Spawn(0xC, 0x10, pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer > 0x60 && (game_frame_counter & 7) == 0) {
        for (i = 0; i < 8; i += 2) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.fade = 0xF;
            effect_particle_params.unk_08 = spell->timer;
            effect_particle_params.ctrl = 0;
            effect_particle_params.unk_0C = spell->pos[1];
            effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 12.0f + 8.0f;
            effect_particle_extra.unk_10 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5f + 0.5f;
            rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4) + PI / 16;
            rot[1] = spell->rot[1] - PI / 4 + (rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
            rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
            pos[0] = spell->pos[0] + (32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
            pos[1] = spell->pos[1];
            pos[2] = spell->pos[2] + (32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
            kind = rand() % 2;
            effect_particle_params.ctrl = 0;
            PARTICLE_CTRL_BITS(&effect_particle_params)->top = 1;
            scale.vec[2] = scale.vec[1] = scale.vec[0] = 0.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 128.0f;
            Particle_Spawn(kind + 0x27, 0x1B, pos, rot, scale.vec, color.vec);
        }
    }
}
