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

void FloatOrbSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    /* retail sets up these vectors and never uses them */
    (void)pos;
    (void)rot;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 0.8f) != 0) {
        spell->timer = 0x12D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x200, 0x2B006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x2B006C, spell->pos, 2560.0f);

        return;
    }

    spell->pos[1] += sinf((f32)(game_frame_counter & 0x7F) * 0.0078125f * TWO_PI) * 0.5f;
    if (spell->timer == 1) {
        spell->timer = 0x12D;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x200, 0x2B006C, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x201, 0x2B006C, spell->pos, 2560.0f);

        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
    effect_particle_extra.unk_08 = (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(color.vec, 1, 1.0f);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 0.5f;
    color.vec[3] = 128.0f;
    Particle_Spawn(0x3C, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
}

INCLUDE_ASM(func_00182720);
