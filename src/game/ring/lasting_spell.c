#include "common.h"
#include "actor.h"
#include "particle.h"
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
