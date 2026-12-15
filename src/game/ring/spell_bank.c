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

void Spell_BankWithTurn(Spell *spell) {
    f32 turn;

    turn = SPELL_WORK(spell, SpellWorkBank)->prev_yaw - spell->rot[1];
    turn -= (turn > PI) ? TWO_PI : ((turn < -PI) ? -TWO_PI : 0.0f);
    SPELL_WORK(spell, SpellWorkBank)->prev_yaw = spell->rot[1];
    spell->rot[2] = spell->rot[2] * 0.9f + turn * 2.0f;
}

void func_0019D808(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    s32 unused;
    s32 i;

    unused = rand() % 10; /* retail draws a number it never uses */
    (void)unused;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3C) {
        for (i = 0; i < 3; i++) {
            effect_particle_params.life = 0x1C;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                    effect_particle_extra.unk_0C = 0.0f;
            effect_particle_extra.color[0] = 128.0f;
            effect_particle_extra.color[1] = 124.0f;
            effect_particle_extra.color[2] = 108.0f;
            size.vec[1] = 8.0f;
            size.vec[0] = 0.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + (f64)-HALF_PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[2] = 0.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
            Particle_Spawn(0x29, 0x12, spell->pos, rot, size.vec, color.vec);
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
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.unk_10 = 0.08f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (3.0 * (f64)(PI / 4.0f)) + (f64) -
                     (PI / 4.0f);
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            size.vec[0] = size.vec[1] = size.vec[2] = 4.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 192.0f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, size.vec, color.vec);
        }
    }

    if (spell->timer < 0x23) {
        return;
    }

    if (game_frame_counter & 1) {
        return;
    }

    size.vec[0] = 0.0f;
    size.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[1] = 144.0f;
    effect_particle_extra.unk_10 = 0.0f;
    color.vec[0] = 96.0f;
    effect_particle_extra.color[2] = 96.0f;
    color.vec[1] = 108.0f;
    color.vec[2] = 32.0f;
    Vector_Copy(pos, spell->pos);
    rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    size.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 32.0f;
    pos[0] -= size.vec[2] * cosf(rot[0]) * sinf(rot[1]);
    pos[1] -= size.vec[2] * sinf(rot[0]);
    pos[2] -= size.vec[2] * cosf(rot[0]) * cosf(rot[1]);
    effect_particle_params.life = rand() % 5 + 0xF;
    Particle_Spawn(1, 0x10, pos, rot, size.vec, color.vec);
}

static inline void Particle_SetSpiralBurstInline(s32 life, u8 mask, s32 delay) {
    /* Keep the control clear and lifetime store in order. */
    volatile ParticleParams *params = &effect_particle_params;
    ParticleSpiralControl *control = &effect_particle_spawn.spiral.control;
    /* The mode write must follow the lifetime store even with a zero mask. */
    volatile ParticleSpiralControl *dest = control;
    u8 mode;

    params->ctrl = 0;
    mode = control->mode | mask;
    params->life = life;
    dest->mode = mode;
    PARTICLE_SPAWN_PARAMS(spiral).scale_delay = delay;
    PARTICLE_SPAWN_PARAMS(spiral).radius_delay = 0;
}

void HoverOrbSpell_EmitSpirals(Spell *spell) {
    f32 unused[4]; /* The identity vector is initialized but never read. */
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 *pos;
    s32 lifetime;
    s32 scale_delay;
    s32 scale_index;

    memset(unused, 0, sizeof(unused));
    unused[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer < 46) {
        effect_particle_extra.unk_00 = 128.0f;
        lifetime = 60;
        scale_delay = 40;
        PARTICLE_SPAWN_PARAMS(spiral).life = lifetime;
        PARTICLE_SPAWN_PARAMS(spiral).radius_delay = 40;
        PARTICLE_SPAWN_PARAMS(spiral).scale_delay = scale_delay;
        Particle_SetSpawnControlInline(0);
        pos = spell->pos;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_0C = PI / 32.0f;
        effect_particle_extra.unk_10 = -10.0f;
        effect_particle_extra.color[0] = -0.2f;
        effect_particle_extra.color[1] = -10.0f;
        effect_particle_extra.color[2] = 0.0f;
        size.vec[0] = size.vec[1] = size.vec[2] = 2.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x22, 0x29, pos, rot, &size, &color);
        if ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) > 0.3f) {
            return;
        }

        lifetime = 45;
        scale_delay = 30;
        Particle_SetSpiralBurstInline(lifetime, 0, scale_delay);
        scale_index = rand() % 3;
        effect_particle_extra.unk_00 = size.vec[0] * 0.5f * 20.0f;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_10 = -5.0f;
        effect_particle_extra.unk_0C = PI / 8.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[0] = -0.1f;
        effect_particle_extra.color[2] = 0.0f;
        PARTICLE_SPAWN_PARAMS(spiral).scale_milli = (scale_index + 5) * 1000;
        PARTICLE_SPAWN_PARAMS(spiral).target_scale_milli =
                PARTICLE_SPAWN_PARAMS(spiral).scale_milli >> 2;
        rot[0] = HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x1F, 0x2A, pos, rot, &size, &color);
    }
}

void func_0019E038(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3C || spell->timer == 0x2D || spell->timer == 0x28) {
        if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
            effect_particle_params.life = 0x30;
            effect_particle_params.fade = 0x18;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                    effect_particle_extra.unk_0C = 0.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 64.0f;
            Vector_Copy(pos, spell->pos);
            pos[1] = floor_y - 5.0f;
            rot[0] = HALF_PI;
            scale.vec[0] = 6.0f;
            scale.vec[1] = 16.0f;
            scale.vec[2] = rot[1] = rot[2] = 0.0f;
            rot[3] = 1.0f;
            menu_spell_get_palette_color(color.vec, 4, 1.0f);
            Particle_Spawn(0x2A, 0x12, pos, rot, scale.vec, color.vec);
        }
    }
}
