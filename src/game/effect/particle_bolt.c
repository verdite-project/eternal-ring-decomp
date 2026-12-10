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

INCLUDE_ASM(func_00160518);
INCLUDE_ASM(func_001608F0);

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
