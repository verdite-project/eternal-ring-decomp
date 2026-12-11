/*
 * func_001AE7A0 (0x1AE7A0): near 12.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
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
#include "game/ui.h"
#include "include_asm.h"

void RankSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x65;
        spell->max_timer = 0x65;
        spell->state = 1;
    }
}

void RankSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356040;
    color = D_003560A0;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 0.0f);
    if (hit != 0) {
        target = spell->target;
        switch (hit) {
        case 0x200:
            effect_w29_b_max_actor_rank(target, 0x258);
        case 1:
            sound_ops_a_play_se_3d(0x205, 0x3C006C, spell->pos, 2560.0f);
            spell->timer = 0x3D;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        case 0x100:
            break;
        }
    } else {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = PI - (f32)(game_frame_counter & 0x3F) * TWO_PI / 64.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        Particle_Spawn(0x1C, 0xA, spell->pos, rot, scale.vec, color.vec);
        rot[0] = 0.0f;
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        Particle_Spawn(0x22, 9, spell->pos, rot, scale.vec, color.vec);
        Particle_Spawn(0x22, 9, spell->pos, rot, scale.vec, color.vec);
    }
}

void func_001AE7A0(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 height;
    f32 level;
    f32 bottom;
    f32 fade;

    level = (f32)(spell->timer % 10) * 0.025f + -1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_003560A0;
    if (spell->timer == 0x3C) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    if (spell->timer < 0xB) {
        fade = (f32)spell->timer / 10.0f;
    } else {
        fade = 1.0f;
    }

    if (spell->timer >= 0x32) {
        bottom = 1.0f - 2.0f * (f32)(0x3C - spell->timer) / 10.0f;
    } else {
        bottom = -1.0f;
    }

    if (spell->timer == 0x3C) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F9, 0x410050, spell->pos, 2560.0f);
    } else if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }

    if (ui_menu_effect_probe_max_c(spell, &height) != 0 ||
            effect_w33_c_follow_target_center(spell) != 0) {
        spell->timer = 1;
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
        return;
    }

    while (level < 1.0f) {
        if (level < bottom) {
            level += 0.25f;
        } else {
            f32 width;

            width = height * ui_menu_effect_sin_acos_c(level);
            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl = 0;
            rot[0] = HALF_PI;
            scale.vec[2] = scale.vec[1] = scale.vec[0] = width;
            rot[1] = rot[2] = 0.0f;
            Vector_Copy(pos, spell->pos);
            pos[1] -= level * height * 25.0f;
            level += 0.25f;
            Vector_Scale(color.vec, color.vec, fade);
            Particle_Spawn(0x17, 0xA, pos, rot, scale.vec, color.vec);
        }
    }

    if (!(spell->timer & 3)) {
        effect_particle_params.unk_0C = 0x1E;
        effect_particle_extra.unk_00 = 0.0f;
        effect_particle_params.life = 0x1E;
        PARTICLE_CTRL_BITS(&effect_particle_params)->top |= 1;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_0C = PI / 8.0f;
        effect_particle_extra.unk_10 = height * -3.0f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.unk_10 = height * 500.0f;
        effect_particle_params.unk_14 = height * 500.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[0] = -0.0f;
        rot[0] = 0.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Vector_Copy(pos, spell->pos);
        pos[1] += level * height * 25.0f;
        menu_spell_get_palette_color(color.vec, 4, 0.75f);
        Particle_Spawn(0x39, 0x2A, pos, rot, scale.vec, color.vec);
    }
}
