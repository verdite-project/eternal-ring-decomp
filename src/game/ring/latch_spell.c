#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/core.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "sdk/math.h"
#include "sdk/string.h"

void LatchSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->timer = 0x79;
        spell->max_timer = 0x79;
        spell->state = 1;
        sound_ops_a_play_se_3d(0x1FB, 0x36006C, spell->pos, 2560.0f);
    }
}

/* Size of the latch sprite: grows over the first 30 frames, then pulses with the timer. */
static inline f32 LatchSpell_CalcPulseSize(u32 timer) {
    if (timer < 0x1E) {
        return (f32)timer / 30.0f;
    }

    return sin_cos_table[(timer & 0x3F) << 6] * 0.05f + 0.95f;
}

void LatchSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 0.0f) != 0) {
        spell->state = 2;
        spell->timer = 0x12D;
        SPELL_WORK(spell, SpellWorkEmit)->radius_scale = ring_cast_e_get_target_scale(spell);
        effect_w29_b_max_actor_mark(spell->target, 0x12C);
        sound_ops_a_play_se_3d(0x209, 0x43006C, spell->pos, 2560.0f);

        return;
    }

    size = LatchSpell_CalcPulseSize(spell->timer);
    spell->pos[1] += sinf((f32)(spell->timer & 0x3F) * 0.015625f * TWO_PI) * 0.5f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[2] = size;
    scale.vec[1] = size;
    scale.vec[0] = size;
    menu_spell_get_palette_color(color.vec, 2, 1.0f);
    rot[0] = PI - (f32)(game_frame_counter & 0x7F) * 0.0078125f * TWO_PI;
    rot[1] = PI - ((f32)(game_frame_counter % 192) / 192.0f) * TWO_PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x19, 0xA, spell->pos, rot, &scale, &color);
    rot[0] = HALF_PI - (f32)(game_frame_counter & 0x7F) * 0.0078125f * TWO_PI;
    rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
    rot[1] = PI - ((f32)(game_frame_counter % 192) / 192.0f) * TWO_PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x19, 0xA, spell->pos, rot, &scale, &color);
}

void LatchSpell_Cling(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 shade;
    ActorCtrl *target;
    f32 center_y;

    shade = sin_cos_table[(spell->timer & 0x1F) << 7] * 0.25f + 0.75f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    target = spell->target;
    if (target != NULL && target->health <= 0) {
        effect_w29_b_max_actor_mark(target, 0);
    }

    if (spell->timer > 0x10E) {
        if (target == NULL) {
            spell->timer = 0x1E;

            return;
        }

        center_y = target->actor->pos[1] - target->actor->height * 0.5f;
        spell->pos[0] += (target->actor->pos[0] - spell->pos[0]) / (f32)(spell->timer - 0x10E);
        spell->pos[1] += (center_y - spell->pos[1]) / (f32)(spell->timer - 0x10E);
        spell->pos[2] += (target->actor->pos[2] - spell->pos[2]) / (f32)(spell->timer - 0x10E);
        scale.vec[0] = (SPELL_WORK(spell, SpellWorkEmit)->radius_scale - 1.0f) / 30.0f *
                               (f32)(0x12C - spell->timer) +
                       1.0f;
    }

    if (spell->timer < 0x1E) {
        scale.vec[0] = SPELL_WORK(spell, SpellWorkEmit)->radius_scale * ((f32)spell->timer / 30.0f);
    }

    if (spell->timer - 0x1E < 0xF1) {
        if (effect_w33_c_follow_target_center(spell) != 0) {
            spell->timer = 0x1E;

            return;
        }

        scale.vec[0] = SPELL_WORK(spell, SpellWorkEmit)->radius_scale;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[2] = scale.vec[0];
    scale.vec[1] = scale.vec[0];
    menu_spell_get_palette_color(color.vec, 2, shade);
    rot[0] = PI - (f32)(game_frame_counter & 0x7F) * 0.0078125f * TWO_PI;
    rot[1] = PI - ((f32)(game_frame_counter % 192) / 192.0f) * TWO_PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x19, 0xA, spell->pos, rot, &scale, &color);
    rot[0] = HALF_PI - (f32)(game_frame_counter & 0x7F) * 0.0078125f * TWO_PI;
    rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
    rot[1] = PI - ((f32)(game_frame_counter % 192) / 192.0f) * TWO_PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x19, 0xA, spell->pos, rot, &scale, &color);
}
