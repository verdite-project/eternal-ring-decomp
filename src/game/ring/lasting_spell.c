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
#include "game/sound.h"
#include "game/ui.h"
#include "include_asm.h"

void LastingSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1FB, 0x2D006C, spell->pos, 2560.0f);
        spell->timer = 0xB5;
        spell->max_timer = 0xB5;
        spell->state = 1;
    }
}

void LastingSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 0.0f);
    if (hit != 0) {
        switch (hit) {
        case 1:
        case 0x200:
            spell->active_flag = 0;
            if (ui_menu_effect_check_target_flag80(spell) == 0 &&
                    ui_menu_effect_has_active_sibling(spell) == 0) {
                sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
                spell->timer = 0x385;
                spell->state = 2;
            } else {
                spell->timer = 2;
                spell->state = 4;
            }

            break;
        case 0x100:
            spell->timer = 2;
            spell->state = 4;
            break;
        }
    } else {
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        Particle_Spawn(0x5E, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        if (!(spell->timer & 7)) {
            effect_particle_params.life = 0x10;
            effect_particle_params.fade = 4;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_0C = 0.0f;
            effect_particle_extra.unk_08 = 0.0f;
            effect_particle_extra.unk_04 = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
            menu_spell_get_palette_color(color.vec, 4, 0.0f);
            scale.vec[0] = 2.0f;
            Particle_Spawn(0x5F, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
        }
    }
}

void LastingSpell_HoldTarget(Spell *spell) {
    s32 kinds[8] = { 0x70, 0x72, 0x71, 0x6F, 0x6C, 0x6E, 0x6D, 0x6B };
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    s32 elapsed;
    s32 idx;
    s32 i;

    elapsed = (spell->timer >= 0x348) ? spell->timer - 0x348 : 0;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    target = spell->target;
    scale = D_00356020;
    color = D_00356030;
    if (ui_menu_effect_probe_bounds(spell, scale.vec) != 0) {
        spell->timer = 1;

        return;
    }

    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    for (i = 0; i < 8; i++) {
        ui_menu_effect_calc_radial_offset(i, elapsed, pos);
        Vector_Add(pos, pos, spell->pos);
        Particle_Spawn(kinds[i], 0xA, pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x348 && target != NULL) {
        effect_particle_params.life = rand() % 35 + 0x2D;
        effect_particle_params.fade = 0x23;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 2.0f;
        for (i = 0; i < 8; i++) {
            rot[0] = 0.0f;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            idx = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
            Vector_Copy(pos, spell->pos);
            pos[0] -= target->actor->radius * 1.5f * sin_cos_table[idx];
            pos[2] -= target->actor->radius * 1.5f * sin_cos_table[idx + 0x400];
            Particle_Spawn(0xC, 0x10, pos, rot, scale.vec, color.vec);
        }

        sound_ops_a_play_se_3d(0x20C, 0x3C0080, spell->pos, 2560.0f);
    }

    if (effect_w33_c_follow_target_center(spell) != 0 || spell->timer == 1) {
        spell->timer = 2;
        spell->state = 3;
        spell->active_flag = 0;
    }
}

void LastingSpell_Burst(Spell *spell) {
    s32 kinds[8] = { 0x70, 0x72, 0x71, 0x6F, 0x6C, 0x6E, 0x6D, 0x6B };
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    if (ui_menu_effect_probe_bounds(spell, scale.vec) != 0) {
        return;
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 1;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.unk_0C = floor_y;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    effect_particle_extra.unk_00 = 10.0f;
    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_extra.color[2] = -4.0f;
    effect_particle_extra.color[1] = -4.0f;
    effect_particle_extra.color[0] = -4.0f;
    for (i = 0; i < 8; i++) {
        rot[0] = (f32)(i / 4) * HALF_PI + -0.7853982f;
        rot[1] = (f32)(i % 4) * HALF_PI + -2.3561945f;
        Particle_Spawn(kinds[i], 0x21, spell->pos, rot, scale.vec, color.vec);
    }
}

void LastingSpell_TurnBack(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356090;
    color = D_00356030;
    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x20;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.unk_0C = (s32)floor_y - 25.0f;
    } else {
        effect_particle_params.unk_0C = 999999;
    }

    effect_particle_extra.unk_00 = 4.0f;
    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_extra.color[2] = 2.0f;
    effect_particle_extra.color[1] = 2.0f;
    effect_particle_extra.color[0] = 2.0f;
    spell->rot[1] += PI;
    spell->rot[0] = -spell->rot[0];
    spell->rot[1] -= (spell->rot[1] > PI) ? TWO_PI : ((spell->rot[1] < -PI) ? -TWO_PI : 0.0f);
    Particle_Spawn(0x5E, 0x21, spell->pos, spell->rot, &scale, &color);
}
