#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/math.h"

s32 Particle_SteerArcBolt(Particle *particle, f32 *target_pos, f32 *rot) {
    f32 step_vel[4];
    f32 dist;
    f32 jitter;
    f32 angle_x;
    f32 angle_y;

    memset(step_vel, 0, sizeof(step_vel));
    step_vel[3] = 1.0f;
    step_vel[0] = PARTICLE_WORK(particle, ParticleWorkArcBolt)->vel[0];
    step_vel[1] = PARTICLE_WORK(particle, ParticleWorkArcBolt)->vel[1];
    step_vel[2] = PARTICLE_WORK(particle, ParticleWorkArcBolt)->vel[2];
    Effect_TurnToward(target_pos, rot, step_vel, PI);
    dist = Vec_Distance3D(step_vel, target_pos);
    if (PARTICLE_WORK(particle, ParticleWorkArcBolt)->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * HALF_PI) / PARTICLE_WORK(particle, ParticleWorkArcBolt)->speed;
    }

    if ((dist < (particle->scale[2] * 50.0f)) ||
            ((particle->fade_start > PARTICLE_WORK(particle, ParticleWorkArcBolt)->max_steps) &&
                    (PARTICLE_WORK(particle, ParticleWorkArcBolt)->max_steps != 0))) {
        PARTICLE_WORK(particle, ParticleWorkArcBolt)->mode &= 0xF0;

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
