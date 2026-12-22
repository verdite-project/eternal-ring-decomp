/* The wave spell's states after its init: spin, gather, strike and fade. */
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
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void WaveSpell_Fly(Spell *spell) {
    f32 rot[4];
    f32 pos_a[4];
    f32 pos_b[4];
    Vec4 scale;
    s32 hit;
    f32 radius;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(pos_a, 0, sizeof(pos_a));
    pos_a[3] = 1.0f;
    memset(pos_b, 0, sizeof(pos_b));
    scale = effect_scale_one_vec4;
    pos_b[3] = 1.0f;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = Spell_CheckHits(spell, 2, 1.0f);
    if (hit != 0) {
        if (((spell->flags & 0x300) >> 8) == 2 || ring_cast_a_check_target_timeout(spell) == 0 ||
                hit == 0x100) {
            spell->state = 4;
            spell->timer = 2;

            return;
        }

        if (ring_cast_a_probe_max_height(spell, &SPELL_WORK(spell, SpellWorkWave)->max_height) !=
                0) {
            spell->timer = 1;
        } else {
            spell->state = 2;
            spell->timer = 211;
            effect_w29_b_max_actor_mark(spell->target, 210);
        }

        return;
    }

    radius = (sinf((f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI) * 0.5f + 1.0f) * 24.0f;
    WaveSpell_OrbitPointPair(spell, pos_a, pos_b, radius);
    if (spell->timer == 1) {
        spell->state = 4;
        spell->timer = 2;

        return;
    }

    rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    scale.vec[0] = 0.5f;
    scale.vec[1] = 0.875f;
    func_001A8F58(pos_a, rot, scale.vec, 128.0f);
    func_001A8F58(pos_b, rot, scale.vec, 128.0f);
    WaveSpell_EmitBeam(spell, pos_a, pos_b);
    WaveSpell_EmitBeam(spell, pos_b, pos_a);
    ring_w37_g_spawn_floor_ripple(spell);
    if (rand() % 100 >= 91) {
        sound_ops_a_play_se_3d(0x20A, 0x340018, spell->pos, 2560.0f);
    }
}

void WaveSpell_Gather(Spell *spell) {
    f32 rot[4];
    f32 pos_a[4];
    f32 pos_b[4];
    Vec4 scale;
    ActorCtrl *target;
    f32 alpha;
    f32 radius;
    f32 target_y;
    s32 i;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(pos_a, 0, sizeof(pos_a));
    pos_a[3] = 1.0f;
    memset(pos_b, 0, sizeof(pos_b));
    target = spell->target;
    pos_b[3] = 1.0f;
    scale = effect_scale_one_vec4;
    effect_w33_c_follow_target_center(spell);
    rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    if (spell->timer > 150) {
        if (target == NULL) {
            spell->timer = 30;
        } else {
            target_y = target->actor->pos[1] - target->actor->height * 0.5f;
            spell->pos[0] += (target->actor->pos[0] - spell->pos[0]) / (f32)(spell->timer - 150);
            spell->pos[1] += (target_y - spell->pos[1]) / (f32)(spell->timer - 150);
            spell->pos[2] += (target->actor->pos[2] - spell->pos[2]) / (f32)(spell->timer - 150);
            radius = (f32)(spell->timer - 150) * 32.0f / 60.0f;
            scale.vec[0] = (SPELL_WORK(spell, SpellWorkWave)->max_height - 0.5f) * 4.0f *
                                   ((f32)(210 - spell->timer) / 60.0f) +
                           2.0f;
            scale.vec[1] = (f32)(spell->timer - 150) / 60.0f * 0.875f;
            alpha = 128.0f - (f32)(210 - spell->timer) * 112.0f / 60.0f;
            WaveSpell_OrbitPointPair(spell, pos_a, pos_b, radius);
            func_001A8F58(pos_a, rot, scale.vec, alpha);
            func_001A8F58(pos_b, rot, scale.vec, alpha);
        }
    } else if (spell->timer < 30) {
        spell->state = 3;
        spell->timer = 61;
    } else {
        alpha = 32.0f;
        scale.vec[1] = 0.0f;
        scale.vec[0] = SPELL_WORK(spell, SpellWorkWave)->max_height * 4.0f;
        func_001A8F58(spell->pos, rot, scale.vec, alpha);
        func_001A8F58(spell->pos, rot, scale.vec, alpha);
        for (i = 0; i < 3; i++) {
            ring_cast_a_spawn_random_bolt(spell, SPELL_WORK(spell, SpellWorkWave)->max_height);
        }

        if (rand() % 100 >= 81) {
            sound_ops_a_play_se_3d(0x20A, 0x340030, spell->pos, 2560.0f);
        }
    }
}

void WaveSpell_Strike(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    s32 damage;
    s32 unused;
    s32 i;

    /* Retail draws rand() % 10 and drops the result. */
    unused = rand() % 10;
    (void)unused;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    target = spell->target;
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3C && target != NULL) {
        damage = target->health >= 1 ? target->health : 1;
        target->hit_damage += damage;
        if (((spell->flags & 0x300) >> 8) == 1) {
            target->player_damage += damage;
        }
    }

    if (spell->timer == 0x3C) {
        for (i = 0; i < 3; i++) {
            effect_particle_params.life = 0x1C;
            scale.vec[1] = 8.0f;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            scale.vec[0] = effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                    effect_particle_extra.unk_0C = 0.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927f + -1.5707963705062866;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
            rot[2] = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 9, 1.0f);
            menu_spell_get_palette_color(color.vec, 9, 0.0f);
            Particle_Spawn(0x29, 0x12, spell->pos, rot, &scale, &color);
            sound_ops_a_play_se_3d(0x1FA, 0x300070, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 0x2D) {
        for (i = 0; i < 32; i++) {
            effect_particle_params.life = 0x60;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.fade = 0x20;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.unk_10 = 0.08f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.356194555759429931640625 +
                     -0.785398185253143310546875;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
            scale.vec[2] = 4.0f;
            scale.vec[1] = 4.0f;
            scale.vec[0] = 4.0f;
            color.vec[2] = 192.0f;
            color.vec[1] = 192.0f;
            color.vec[0] = 192.0f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, &scale, &color);
        }
    }

    if (spell->timer >= 0x23 && !(game_frame_counter & 1)) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        Vector_Copy(pos, spell->pos);
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
        scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 32.0f;
        pos[0] -= scale.vec[2] * cosf(rot[0]) * sinf(rot[1]);
        pos[1] -= scale.vec[2] * sinf(rot[0]);
        pos[2] -= scale.vec[2] * cosf(rot[0]) * cosf(rot[1]);
        effect_particle_params.life = rand() % 5 + 0xF;
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 1.0f);
        menu_spell_get_palette_color(color.vec, 5, 0.0f);
        Particle_Spawn(1, 0x10, pos, rot, &scale, &color);
    }
}

void func_0019B270(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 zero;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Spell_CheckHits(spell, 2, 1.0f);
    sound_ops_a_play_se_3d(0x208, 0x370040, spell->pos, 2560.0f);
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[2] = 96.0f;
    effect_particle_extra.color[1] = 96.0f;
    color.vec[0] = 192.0f;
    color.vec[2] = 144.0f;
    color.vec[1] = 144.0f;
    for (i = 0; i < 16; i++) {
        scale.vec[0] = scale.vec[1] = scale.vec[2] =
                (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f + 0.1f;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
        effect_particle_extra.unk_04 =
                effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
        rot[2] = (f32)i * 6.2831855f * 0.0625f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, &scale, &color);
    }

    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;
    zero = effect_particle_extra.unk_10;
    rot[2] = zero;
    color.vec[1] = color.vec[0] = 64.0f;
    rot[1] = zero;
    rot[0] = zero;
    scale.vec[0] = zero;
    color.vec[2] = 96.0f;
    rot[3] = 1.0f;
    scale.vec[1] = 2.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
}
