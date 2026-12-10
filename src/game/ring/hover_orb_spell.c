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
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void HoverOrbSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x169;
    }
}

void HoverOrbSpell_Hover(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 unused;
    f32 zero;

    /* Retail draws rand() % 10 and drops the result. */
    unused = rand() % 10;
    (void)unused;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer > 0x122) {
        effect_spell_state_funcs[0](spell);
    }

    spell->pos[1] += sinf((game_frame_counter & 0x3F) * (1.0f / 64.0f) * TWO_PI) * 0.5f;
    SPELL_WORK(spell, SpellWorkSpin)->spin_a += PI / 256.0f;
    SPELL_WORK(spell, SpellWorkSpin)->spin_a -=
            (SPELL_WORK(spell, SpellWorkSpin)->spin_a > PI) ? TWO_PI : 0.0f;
    SPELL_WORK(spell, SpellWorkSpin)->spin_b += PI / 128.0f;
    SPELL_WORK(spell, SpellWorkSpin)->spin_b -=
            (SPELL_WORK(spell, SpellWorkSpin)->spin_b > PI) ? TWO_PI : 0.0f;
    if (spell->timer > 0x1E) {
        effect_particle_params.life = 4;
        effect_particle_params.fade = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[0] = 192.0f;
        effect_particle_extra.color[1] = 128.0f;
        effect_particle_extra.color[2] = 80.0f;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[0] = sinf((game_frame_counter & 0x3F) * (1.0f / 64.0f) * TWO_PI) * 0.25 + 2.0;
        scale.vec[1] = scale.vec[0] * 0.5f;
        color.vec[0] = sinf((game_frame_counter & 0xF) * (1.0f / 16.0f) * TWO_PI) * 32.0f + 128.0f;
        color.vec[1] = color.vec[2] =
                sinf((game_frame_counter & 0x1F) * (1.0f / 32.0f) * TWO_PI) * 32.0f + 32.0f;
        Particle_Spawn(0x22, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        rot[0] = SPELL_WORK(spell, SpellWorkSpin)->spin_a + effect_particle_extra.unk_04;
        rot[1] = SPELL_WORK(spell, SpellWorkSpin)->spin_b + effect_particle_extra.unk_04;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[2] = (game_frame_counter & 0x3F) * (1.0f / 64.0f) * TWO_PI;
        color.vec[0] = color.vec[1] = color.vec[2] =
                sinf((game_frame_counter & 0xF) * (1.0f / 16.0f) * TWO_PI) * 32.0f + 128.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
        Particle_Spawn(0x1F, 0xA, spell->pos, rot, scale.vec, color.vec);
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = 0.0f;
        zero = effect_particle_extra.unk_04;
        rot[1] = zero - SPELL_WORK(spell, SpellWorkSpin)->spin_a;
        rot[2] = zero - SPELL_WORK(spell, SpellWorkSpin)->spin_b;
        Particle_Spawn(0x1F, 0xA, spell->pos, rot, scale.vec, color.vec);
        effect_particle_extra.unk_0C = effect_particle_extra.unk_08 = effect_particle_extra.unk_04 =
                zero;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[1] = zero - SPELL_WORK(spell, SpellWorkSpin)->spin_a;
        zero -= SPELL_WORK(spell, SpellWorkSpin)->spin_b;
        rot[0] = zero;
        rot[2] = (game_frame_counter & 0x7F) * (1.0f / 128.0f) * TWO_PI;
        Particle_Spawn(0x1F, 0xA, spell->pos, rot, scale.vec, color.vec);
        if (func_0017C738(spell, 2, 1.0f) != 0) {
            spell->state = 2;
            spell->timer = 0x3D;
        }
    } else {
        effect_particle_params.life = 4;
        effect_particle_params.fade = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[0] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[0] = (f32)spell->timer * 0.066f;
        scale.vec[1] = 0.0f;
        color.vec[0] = sinf((game_frame_counter & 0xF) * (1.0f / 16.0f) * TWO_PI) * 32.0f + 128.0f;
        color.vec[1] = color.vec[2] =
                sinf((game_frame_counter & 0x1F) * (1.0f / 32.0f) * TWO_PI) * 32.0f + 32.0f;
        Particle_Spawn(0x22, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        rot[0] = SPELL_WORK(spell, SpellWorkSpin)->spin_a + effect_particle_extra.unk_04;
        rot[1] = SPELL_WORK(spell, SpellWorkSpin)->spin_b + effect_particle_extra.unk_04;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[2] = (game_frame_counter & 0x3F) * (1.0f / 64.0f) * TWO_PI;
        color.vec[0] = color.vec[1] = color.vec[2] =
                sinf((game_frame_counter & 0xF) * (1.0f / 16.0f) * TWO_PI) * 32.0f + 128.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = (f32)spell->timer / 30.0f;
        Particle_Spawn(0x1F, 0xA, spell->pos, rot, scale.vec, color.vec);
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = 0.0f;
        zero = effect_particle_extra.unk_04;
        rot[1] = zero - SPELL_WORK(spell, SpellWorkSpin)->spin_a;
        rot[2] = zero - SPELL_WORK(spell, SpellWorkSpin)->spin_b;
        Particle_Spawn(0x1F, 0xA, spell->pos, rot, scale.vec, color.vec);
        effect_particle_extra.unk_0C = effect_particle_extra.unk_08 = effect_particle_extra.unk_04 =
                zero;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = zero - SPELL_WORK(spell, SpellWorkSpin)->spin_b;
        zero -= SPELL_WORK(spell, SpellWorkSpin)->spin_a;
        rot[1] = zero;
        rot[2] = (game_frame_counter & 0x7F) * (1.0f / 128.0f) * TWO_PI;
        Particle_Spawn(0x1F, 0xA, spell->pos, rot, scale.vec, color.vec);
    }
}

void HoverOrbSpell_Land(Spell *spell) {
    f32 floor_y;

    if (spell->timer == 0x2D) {
        if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
            spell->pos[1] = floor_y;
        }

        sound_ops_a_play_se_3d(0x1FA, 0x3C006C, spell->pos, 4096.0f);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer >= 0x1F) {
        func_0017C738(spell, 4, 1.0f);
    }

    func_0019D808(spell);
    func_0019DD48(spell);
    func_0019E038(spell);
}
