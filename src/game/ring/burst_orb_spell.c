#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void BurstOrbSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 strength;
    f32 dist;

    memset(pos, 0, sizeof(pos));
    strength = 1.0f;
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    effect_w33_c_find_spell_target(spell);
    effect_spell_state_funcs[0](spell);
    if (spell->timer < 0x3C) {
        strength = (f32)spell->timer / 60.0f;
    } else if (spell->timer >= 0x155) {
        strength = (f32)(0x190 - spell->timer) / 60.0f;
    }

    if ((game_frame_counter & 3) == 0) {
        effect_particle_params.life = 8;
        effect_particle_params.fade = 4;
        effect_particle_extra.unk_0C = PI / 32.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.6f);
        menu_spell_get_palette_color(color.vec, 8, 0.3f);
        scale.vec[1] = strength;
        scale.vec[0] = strength * 0.05f;
        Particle_Spawn(0x49, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
        rot[1] = spell->rot[1];
        rot[0] = spell->rot[0] + HALF_PI;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        rot[2] = 0.0f;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        scale.vec[0] = 0.0f;
        effect_particle_extra.color[2] = 127.0f;
        effect_particle_extra.color[1] = 127.0f;
        effect_particle_extra.color[0] = 127.0f;
        scale.vec[1] = strength;
        Particle_Spawn(0x39, 0x12, spell->pos, rot, scale.vec, color.vec);
    }

    if ((game_frame_counter & 3) == 2) {
        effect_particle_params.life = 8;
        effect_particle_params.fade = 4;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = PI / 32.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        scale.vec[0] = strength * 0.05f;
        scale.vec[1] = strength * 0.75f;
        Particle_Spawn(0x49, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
    }

    if ((game_frame_counter & 0x1F) == 0) {
        effect_particle_params.ctrl = 0;
        Vector_Copy(pos, spell->pos);
        rot[0] = -spell->rot[0] + PI / 8.0f -
                 (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4.0f);
        rot[1] = spell->rot[1] + PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : 0.0f;
        dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f + 32.0f;
        pos[0] -= dist * cosf(rot[0]) * sinf(rot[1]);
        pos[1] -= dist * sinf(rot[0]);
        pos[2] -= dist * cosf(rot[0]) * cosf(rot[1]);
        burst_orb_spell_bursts[0](spell, pos);
    }

    if ((game_frame_counter & 0x1F) == 0x10) {
        effect_particle_params.ctrl = 0;
        burst_orb_spell_bursts[0](spell, spell->pos);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Spell_CheckHits(spell, 2, 0.6f);
}

void BurstOrbSpell_Burst(Spell *spell, f32 *pos) {
    f32 at[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    /* retail sets up this vector and never uses it */
    (void)at;
    sound_ops_a_play_se_3d(0x202, 0x3C006C, spell->pos, 2560.0f);
    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 0x14;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            PI / 32.0f;
    scale.vec[1] = 2.0f;
    scale.vec[0] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 0, 0.4f);
    Particle_Spawn(0x1E, 0x12, pos, spell->rot, scale.vec, color.vec);
    for (i = 1; i >= 0; i--) {
        effect_particle_params.life = 0x20;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 3.5f;
        rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.4f);
        Particle_Spawn(0x1F, 0x12, pos, rot, scale.vec, color.vec);
    }

    effect_particle_params.life = 0x18;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = 0.0f;
    scale.vec[1] = 6.0f;
    rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.6f);
    menu_spell_get_palette_color(color.vec, 4, 0.4f);
    Particle_Spawn(0x29, 0x12, pos, rot, scale.vec, color.vec);
    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0xC;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 = 4;
    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 32.0f;
    scale.vec[1] = 8.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
    scale.vec[0] = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 0.0f);
    Particle_Spawn(0xC, 0x10, pos, spell->rot, scale.vec, color.vec);
    effect_particle_extra.color[0] = 0.0f;
    effect_particle_extra.color[2] = 48.0f;
    effect_particle_extra.color[1] = 48.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
    scale.vec[0] = 0.0f;
    scale.vec[1] = 6.0f;
    Particle_Spawn(0xC, 0x10, pos, spell->rot, scale.vec, color.vec);
    menu_spell_clear_extra(spell);
}
