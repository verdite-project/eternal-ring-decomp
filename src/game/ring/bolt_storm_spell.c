/* The bolt storm spell's update: it gathers, then scatters 32 bolt spells. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/sound.h"

void BoltStormSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 grow;
    f32 alpha;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0xC8) {
        effect_particle_params.life = 5;
        effect_w29_b_spawn_spell(
                0xC, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 0xB9) {
        if (spell->timer == 0xB8) {
            spell->se_slot = sound_ops_a_play_se_3d_loop(0x210, 0x22006C, spell->pos, 2560.0f);
        }

        if (spell->timer > 0x40) {
            effect_spell_state_funcs[0](spell);
        } else if (spell->timer == 0x40) {
            for (i = 0; i < 32; i++) {
                rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927f + -1.5707964f;
                rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
                effect_w29_b_spawn_spell(0x54, spell->pos, rot, spell->kind, spell->flags)->meta =
                        SPELL_DEF(0x2D);
            }

            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            sound_ops_a_play_se_3d(0x1FB, 0x350080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x390080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x3C0080, spell->pos, 2560.0f);
        } else {
            color.vec[0] = color.vec[1] = color.vec[2] = 2.0f * (f32)spell->timer;
        }

        if (spell->timer <= 0x40) {
            grow = (f32)spell->timer * 0.015625f;
        } else {
            grow = 1.0f;
        }

        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = scale.vec[1] = scale.vec[2] = grow * 0.3;
        rot[2] = 3.1415927410125732421875 -
                 (f32)(game_frame_counter & 7) * 0.125 * 6.283185482025146484375;
        Particle_Spawn(0x8B, 0xA, spell->pos, rot, &scale, &color);
        rot[2] = 3.1415927410125732421875 -
                 (f32)(game_frame_counter & 0x1F) * 0.03125 * 6.283185482025146484375;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = grow * 4.0f * (sinf(rot[2]) * 0.4f + 1.0f);
        rot[2] = 0.0f;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        menu_spell_get_palette_color(color.vec, 5, 0.75f);
        Particle_Spawn(0x22, 9, spell->pos, rot, &scale, &color);
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(color.vec, 4, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        for (i = 0; i < 1; i++) {
            scale.vec[0] = scale.vec[1] = scale.vec[2] =
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f + 0.1f;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
            effect_particle_extra.unk_04 =
                    effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
            rot[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
            menu_spell_get_palette_color(color.vec, 5, 1.0f);
            Particle_Spawn(0x25, 0xC, spell->pos, rot, &scale, &color);
        }

        if (spell->timer - 0x40 <= 0x10) {
            alpha = (f32)(0x50 - spell->timer) * 0.03125f;
            color.vec[1] = 0.0f;
            color.vec[2] = 128.0f;
            color.vec[0] = 128.0f;
            effect_w33_c_spawn_camera_flash(color.vec, alpha);
        }

        if (spell->timer < 0x40) {
            alpha = (f32)spell->timer * 0.0078125f;
            color.vec[1] = 0.0f;
            color.vec[2] = 128.0f;
            color.vec[0] = 128.0f;
            effect_w33_c_spawn_camera_flash(color.vec, alpha);
        }
    }
}
