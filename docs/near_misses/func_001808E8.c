/*
 * func_001808E8 (0x1808E8): near 2.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
/* Spell 7: gathers like the bolt storm, then scatters 32 orb bolts (spell 8); while it gathers
   it draws a ring on the floor under it. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/sound.h"

void func_001808E8(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;
    f32 grow;
    f32 alpha;
    s32 hit;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0xC8) {
        effect_particle_params.life = 4;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 0xB9) {
        if (spell->timer == 0xB8) {
            spell->se_slot = sound_ops_a_play_se_3d_loop(0x210, 0x48006C, spell->pos, 2560.0f);
        }

        if (spell->timer > 0x40) {
            effect_spell_state_funcs[0](spell);
        } else if (spell->timer == 0x40) {
            for (i = 0; i < 32; i++) {
                rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927f + -1.5707964f;
                rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
                effect_w29_b_spawn_spell(8, spell->pos, rot, spell->kind, spell->flags)->meta = SPELL_DEF(4);
            }

            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            sound_ops_a_play_se_3d(0x1FB, 0x430080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x400080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x3C0080, spell->pos, 2560.0f);
        } else {
            color.vec[0] = color.vec[1] = color.vec[2] = 2.0f * (f32)spell->timer;
        }

        if (spell->timer <= 0x40) {
            grow = (f32)spell->timer * 0.015625f;
        } else {
            grow = 1.0f;
        }

        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        rot[2] = 3.1415927410125732421875 - (f32)(game_frame_counter & 7) * 0.125 * 6.283185482025146484375;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = grow;
        Particle_Spawn(0xD, 9, spell->pos, rot, scale.vec, color.vec);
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
        menu_spell_get_palette_color(color.vec, 4, 0.75f);
        Particle_Spawn(0x22, 9, spell->pos, rot, scale.vec, color.vec);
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
            Particle_Spawn(0x25, 0xC, spell->pos, rot, scale.vec, color.vec);
        }

        Timer_GetTicks();
        hit = func_00121438(spell->pos, &floor_y);
        Timer_GetTicks();
        if (hit != 2 && hit != 0) {
            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            effect_particle_extra.unk_04 = 0.0f;
            effect_particle_extra.unk_08 = 0.0f;
            effect_particle_extra.unk_0C = 0.0f;
            Vector_Copy(pos, spell->pos);
            pos[1] = floor_y - 5.0f;
            rot[0] = HALF_PI;
            rot[1] = rot[2] = 0.0f;
            rot[3] = 1.0f;
            scale.vec[0] = scale.vec[1] = scale.vec[2] =
                    (sinf((f32)(game_frame_counter & 0x1F) * 0.03125f * TWO_PI) + 2.0f) * 3.0f;
            menu_spell_get_palette_color(color.vec, 4, 0.64f);
            Particle_Spawn(0x22, 0xA, pos, rot, scale.vec, color.vec);
        }

        if (!(game_frame_counter & 3)) {
            effect_particle_params.ctrl = 0;
            effect_particle_params.life = 0x40;
            effect_particle_extra.unk_00 = 2.0f;
            effect_particle_params.unk_0C = 999999;
            effect_particle_extra.unk_10 = 0.005f;
            effect_particle_params.unk_08 = 0;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            effect_particle_params.fade = 0x20;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 6.0f);
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = 0.32f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, scale.vec, color.vec);
        }

        if (spell->timer - 0x40 <= 0x10) {
            alpha = (f32)(0x50 - spell->timer) * 0.03125f;
            color.vec[0] = color.vec[1] = color.vec[2] = 255.0f;
            effect_w33_c_spawn_camera_flash(color.vec, alpha);
        }

        if (spell->timer < 0x40) {
            alpha = (f32)spell->timer * 0.0078125f;
            color.vec[0] = color.vec[1] = color.vec[2] = 255.0f;
            effect_w33_c_spawn_camera_flash(color.vec, alpha);
        }
    }
}
