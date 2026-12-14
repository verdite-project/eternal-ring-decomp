#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

void Particle_InitBolt(Particle *particle) {
    particle->sub_state = 0;
    particle->timer = particle->duration + 30;
    PARTICLE_WORK(particle, ParticleWorkBolt)->pitch = particle->rot[0];
    particle->rot[0] = -particle->rot[0];
    PARTICLE_WORK(particle, ParticleWorkBolt)->segments += 1;
    PARTICLE_WORK(particle, ParticleWorkBolt)->row %= 3;
}

void Particle_UpdateBolt(Particle *particle) {
    ParticleWorkBolt *bolt;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    /* set up and never read, as in retail */
    Vec4 color;
    s32 branched;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 kind;
    f32 length;
    f32 reach;
    f32 depth;
    f32 fade;

    bolt = PARTICLE_WORK(particle, ParticleWorkBolt);
    branched = 0;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    if (bolt->mode & 0xF) {
        func_001608F0(particle);
    }

    if (particle->timer - 30 != (u32)bolt->spawn_at) {
        if (particle->timer < 31) {
            if (particle->timer >= 28) {
                fade = 0.0f;
            } else {
                fade = ((f32)particle->timer / 27.0f) * 0.5f;
            }

            menu_spell_get_palette_color(particle->color, bolt->mode >> 4, fade);
        }

        return;
    }

again:
    Vector_Copy(rot, particle->rot);
    rot[0] = bolt->pitch;
    pitch_idx = (s32)((rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    Vector_Copy(pos, particle->pos);
    length = particle->scale[2] * 50.0f;
    reach = length * sin_cos_table[pitch_idx + 0x400];
    pos[0] -= reach * sin_cos_table[yaw_idx];
    pos[1] -= length * sin_cos_table[pitch_idx];
    pos[2] -= reach * sin_cos_table[yaw_idx + 0x400];
    if (Particle_SteerBoltToTarget(particle, pos, rot) != 0) {
        return;
    }

    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    color = D_00354DA0;
    item_w44_c_copy_block64(&particle->duration, &effect_particle_params);
    kind = D_003306F8[bolt->row][rand() % 4];
    Vector_Copy(scale, particle->scale);
    if (branched) {
        Particle_PickBoltBranchTarget(particle, &effect_particle_extra);
        scale[0] *= 0.5f;
        scale[1] *= 0.5f;
        depth = scale[2];
        if (0.25f < depth) {
            depth *= 0.75f;
        }

        scale[2] = depth;
        effect_particle_params.unk_14 = (effect_particle_params.unk_14 + 100) / 2;
    }

    Particle_Spawn(kind, 0x32, pos, rot, scale, particle->color);
    if (!branched) {
        if ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) > (f32)bolt->branch_chance / 100.0f) {
            branched = 1;
            goto again;
        }
    }

    bolt->mode &= 0xF0;
    (void)color;
}

void func_001608F0(Particle *particle) {
    f32 pos[4];
    Vec4 scale;
    f32 color[4];
    f32 spread;
    s32 mode;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    scale = D_00354DB0;
    memset(color, 0, sizeof(color));
    color[3] = 1.0f;
    spread = particle->scale[2] * 64.0f;
    if ((PARTICLE_WORK(particle, ParticleWorkBolt)->segments & 3) == 0) {
        effect_particle_params.life = 0xC;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 8;
        mode = PARTICLE_WORK(particle, ParticleWorkBolt)->mode;
        effect_particle_extra.unk_10 = DEG_TO_RAD(60.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, mode >> 4, 1.5f);
        menu_spell_get_palette_color(
                color, PARTICLE_WORK(particle, ParticleWorkBolt)->mode >> 4, 1.0f);
        scale.vec[1] =
                (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.75f) + 0.75f) * particle->scale[2];
        Vector_Copy(pos, particle->pos);
        pos[0] += spread * 0.5f - spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        pos[1] += spread * 0.5f - spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        pos[2] += spread * 0.5f - spread * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        Particle_Spawn(0x22, 0x10, pos, particle->rot, &scale, color);
    }
}

s32 Particle_SteerBoltToTarget(Particle *particle, f32 *target_pos, f32 *rot) {
    ParticleWorkBolt *bolt;
    f32 step_vel[4];
    f32 dist;
    f32 jitter;
    f32 angle_x;
    f32 angle_y;

    bolt = PARTICLE_WORK(particle, ParticleWorkBolt);
    memset(step_vel, 0, sizeof(step_vel));
    step_vel[3] = 1.0f;
    step_vel[0] = bolt->target[0];
    step_vel[1] = bolt->target[1];
    step_vel[2] = bolt->target[2];
    Effect_TurnToward(target_pos, rot, step_vel, PI);
    dist = Vec_Distance3D(step_vel, target_pos);
    if (bolt->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * HALF_PI) / bolt->speed;
    }

    if ((dist < (particle->scale[2] * 50.0f)) ||
            ((bolt->segments > bolt->max_segments) && (bolt->max_segments != 0))) {
        bolt->mode &= 0xF0;

        return 1;
    }

    angle_x = rot[0] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[0] = angle_x;
    angle_x -= (angle_x > PI) ? TWO_PI : ((angle_x < -PI) ? -TWO_PI : 0.0f);
    rot[0] = angle_x;
    angle_y = rot[1] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[1] = angle_y;
    rot[1] = angle_y - ((angle_y > PI) ? TWO_PI : ((angle_y < -PI) ? -TWO_PI : 0.0f));

    return 0;
}

void Particle_PickBoltBranchTarget(Particle *particle, ParticleExtra *extra) {
    f32 delta[4];
    f32 dist;
    f32 pitch;
    f32 yaw;

    memset(delta, 0, sizeof(delta));
    delta[3] = 1.0f;
    delta[0] = extra->unk_04;
    delta[1] = extra->unk_08;
    delta[2] = extra->unk_0C;
    dist = (f32)((f64)Vec_Distance3D(delta, particle->pos) * 0.75);
    Vector_Subtract(delta, delta, particle->pos);
    pitch = atan2f(-delta[0], -delta[2]);
    do {
        pitch += DEG_TO_RAD(30.0f) -
                 ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * DEG_TO_RAD(60.0f));
        pitch -= (pitch > PI) ? TWO_PI : ((pitch < -PI) ? -TWO_PI : 0.0f);
    } while ((pitch > -0.7853982f) || (pitch < -2.3561945f));

    yaw = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    extra->unk_04 = particle->pos[0] - dist * cosf(pitch) * sinf(yaw);
    extra->unk_08 = particle->pos[1] - dist * sinf(pitch);
    extra->unk_0C = particle->pos[2] - dist * cosf(pitch) * cosf(yaw);
}
