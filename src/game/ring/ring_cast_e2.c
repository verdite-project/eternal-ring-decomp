/* Ring core glow emitter and orbit follow helper A. */
#include "common.h"
#include "ring/ring_cast_e.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"

void ring_cast_e_emit_core_glow(Spell *spell) {
    Vec4 scale;
    Vec4 color;
    Vec4 next_color;
    u32 timer;
    f32 fade_scale;
    f32 blend_t;
    u32 color_idx;
    u32 next_idx;

    timer = spell->timer;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    next_color = effect_color_128_vec4;
    fade_scale = 1.0f;
    if (timer < 0x3CU) {
        fade_scale = (f32)timer / 60.0f;
    }

    color_idx = (game_frame_counter & 0xFFU) >> 5;
    next_idx = (color_idx + 1) & 7;
    blend_t = (f32)(game_frame_counter & 0x1FU) * 0.03125f;
    Vector_Scale(&color, &D_0034BFB0[color_idx], blend_t);
    Vector_Scale(&next_color, &D_0034BFB0[next_idx], 1.0f - blend_t);
    Vector_Add(&color, &color, &next_color);
    Vector_Scale(&scale, &scale, fade_scale);
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, &scale, &color);
}

void ring_cast_e_orbit_follow_a(Spell *spell, s32 mode) {
    f32 target_pos[4];
    f32 center_pos[4];
    RingCastETarget *target;
    ActorCtrl *owner;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 horiz;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;
    memset(center_pos, 0, sizeof(center_pos));
    target = SPELL_AS(spell, SpellTargetAny)->target_any;
    center_pos[3] = 1.0f;
    switch ((spell->flags & 0x300) >> 8) {
    case 1:
        Vector_Copy(center_pos, game_camera.pos);
        if (mode == 1) {
            Vector_Copy(spell->rot, &game_camera.rot[0]);
        } else {
            Effect_AimAngles(center_pos, target->pos, &spell->rot[0], &spell->rot[1]);
        }

        break;
    case 2:
        owner = spell->owner;
        if (owner == NULL || (owner->motion.fields.flags & 0x80)) {
            return;
        }

        Vector_Copy(center_pos, owner->actor->pos);
        if (mode == 1) {
            Vector_Copy(spell->rot, spell->owner->actor->rot);
        } else {
            Effect_AimAngles(center_pos, target->pos, &spell->rot[0], &spell->rot[1]);
        }

        break;
    }

    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    horiz = sin_cos_table[pitch_idx + 0x400] * 256.0f;
    target_pos[0] = center_pos[0] - horiz * sin_cos_table[yaw_idx];
    target_pos[1] = center_pos[1] - sin_cos_table[pitch_idx] * 256.0f;
    target_pos[2] = center_pos[2] - horiz * sin_cos_table[yaw_idx + 0x400];
    spell->pos[0] += (target_pos[0] - spell->pos[0]) * 0.5;
    spell->pos[1] += (target_pos[1] - spell->pos[1]) * 0.5;
    spell->pos[2] += (target_pos[2] - spell->pos[2]) * 0.5;
}
