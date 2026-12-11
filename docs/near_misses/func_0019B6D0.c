/*
 * func_0019B6D0 (0x19B6D0): near 14 of 77.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
/* The aura spell's update: six glows circling the player. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game_work.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

void func_0019B6D0(Spell *spell) {
    PlayerRenderWork *render_work;
    f32 angle;
    s32 i;

    render_work = &player_render_work;
    for (i = 0; i < 6; i++) {
        angle = PI - (f32)(render_work->aura_timer_d & 0xFF) * TWO_PI * (1.0f / 256.0f);
        angle += (f32)i / 6.0f * TWO_PI;
        if (angle > PI) {
            angle -= TWO_PI;
        } else if (angle < -PI) {
            angle -= -TWO_PI;
        } else {
            angle -= 0.0f;
        }
        func_0019B808(spell, angle, 1.0f);
    }

    if (player_render_work.aura_timer_d > 0) {
        spell->timer = 2;
    }
}

void func_0019B808(Spell *spell, f32 angle, f32 alpha) {
    f32 pos[4];
    f32 vel[4];
    Vec4 scale;
    f32 color[4];
    s32 idx;

    (void)spell;
    idx = (s32)(angle * 4096.0f / TWO_PI) & 0xFFF;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = D_00355F80;
    color[3] = alpha * 128.0f;
    effect_particle_params.life = 1;
    color[2] = 32.0f;
    effect_particle_params.ctrl = 0;
    vel[1] = angle;
    pos[0] = game_camera.pos[0] - sin_cos_table[idx] * 96.0f;
    pos[1] = player_render_work.eye_height_offset - player_render_work.height * 0.5f;
    pos[2] = game_camera.pos[2] - sin_cos_table[idx + 0x400] * 96.0f;
    color[0] = 32.0f;
    color[1] = 32.0f;
    effect_particle_params.fade = 0;
    Particle_Spawn(0x8C, 0xA, pos, vel, scale.vec, color);
}
