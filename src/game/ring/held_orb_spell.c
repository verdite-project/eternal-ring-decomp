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
#include "game/core.h"
#include "game/sound.h"
#include "game/ui.h"

void HeldOrbSpell_Init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->flags |= 0x10000;
    spell->active_flag = 1;
    spell->timer = 0xC8;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0xC8;
}

void HeldOrbSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    f32 angle[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(angle, 0, sizeof(angle));
    angle[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    if (SPELL_WORK(spell, SpellWorkFall)->charge <= 0.0f) {
        spell->timer = 1;

        return;
    }

    if (SPELL_WORK(spell, SpellWorkFall)->charge >= 1.0f) {
        ui_menu_effect_calc_pulse_scale(spell, scale.vec);
        if (ui_w36_j_spell_spawn_impact(spell) != 0) {
            return;
        }
    } else {
        if (ui_w36_j_spell_align_to_target(spell) != 0) {
            return;
        }

        scale.vec[0] = scale.vec[1] = scale.vec[2] = SPELL_WORK(spell, SpellWorkFall)->charge;
        if (game_frame_counter % 6 == 0) {
            sound_ops_a_play_se_3d(0x20A, 0x480040, spell->pos, 2560.0f);
        }
    }

    angle[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    angle[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    angle[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    menu_spell_get_palette_color(color.vec, 7, 1.0f);
    effect_particle_params.life = 1;
    color.vec[3] = 48.0f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    Particle_Spawn(0x1E, 0xA, spell->pos, angle, scale.vec, color.vec);
    scale.vec[0] *= 1.75f;
    scale.vec[1] *= 1.75f;
    scale.vec[2] *= 1.75f;
    if (!(game_frame_counter & 1)) {
        menu_spell_get_palette_color(color.vec, 7, 1.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 7, 0.5f);
        effect_particle_params.life = 0x10;
        color.vec[3] = 128.0f;
        effect_particle_extra.unk_00 = 0.0f;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        Particle_Spawn(0x20, 0x14, spell->pos, angle, scale.vec, color.vec);
    }
}
