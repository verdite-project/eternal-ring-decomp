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
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void OrbStormSpell_Update(Spell *spell) {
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
    if (spell->timer == 200) {
        effect_particle_params.life = 4;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->attack, 0);
    }

    if (spell->timer < 185) {
        if (spell->timer == 184) {
            spell->se_slot = sound_ops_a_play_se_3d_loop(0x210, 0x48006C, spell->pos, 2560.0f);
        }

        if (spell->timer > 64) {
            effect_spell_state_funcs[0](spell);
        } else if (spell->timer == 64) {
            for (i = 0; i < 32; i++) {
                rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + -HALF_PI;
                rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
                effect_w29_b_spawn_spell(8, spell->pos, rot, spell->attack, spell->flags)->meta =
                        Spell_GetParamsInline(4);
            }

            Sound_StopOrFadeSeSlot(spell->se_slot, 0);
            sound_ops_a_play_se_3d(0x1FB, 0x430080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x400080, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x1FB, 0x3C0080, spell->pos, 2560.0f);
        } else {
            color.vec[0] = color.vec[1] = color.vec[2] = 2.0f * (f32)spell->timer;
        }

        if (spell->timer <= 64) {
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
        rot[2] = 3.1415927410125732421875 -
                 (f32)(game_frame_counter & 7) * 0.125 * 6.283185482025146484375;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = grow;
        Particle_Spawn(0xD, 9, spell->pos, rot, &scale, &color);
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
        Particle_Spawn(0x22, 9, spell->pos, rot, &scale, &color);
        effect_particle_params.life = 20;
        effect_particle_params.fade = 10;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(color.vec, 4, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        for (i = 0; i < 1; i++) {
            scale.vec[0] = scale.vec[1] = scale.vec[2] =
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f + 0.1f;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
            effect_particle_extra.unk_04 =
                    effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
            rot[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            Particle_Spawn(0x25, 0xC, spell->pos, rot, &scale, &color);
        }

        Timer_GetTicks();
        hit = Collision_FindStageFloor(spell->pos, &floor_y);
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
            Particle_Spawn(0x22, 0xA, pos, rot, &scale, &color);
        }

        if (!(game_frame_counter & 3)) {
            effect_particle_params.life = 64;
            effect_particle_extra.unk_00 = 2.0f;
            effect_particle_params.fade = 32;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.005f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 6.0f);
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = 0.32f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, &scale, &color);
        }

        if (spell->timer - 64 <= 16) {
            alpha = (f32)(80 - spell->timer) * 0.03125f;
            color.vec[0] = color.vec[1] = color.vec[2] = 255.0f;
            effect_w33_c_spawn_camera_flash(color.vec, alpha);
        }

        if (spell->timer < 64) {
            alpha = (f32)spell->timer * 0.0078125f;
            color.vec[0] = color.vec[1] = color.vec[2] = 255.0f;
            effect_w33_c_spawn_camera_flash(color.vec, alpha);
        }
    }
}
