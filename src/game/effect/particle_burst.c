#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"

void Particle_StepTowardGoal(Particle *particle) {
    f32 angle;

    particle->pos[0] += (particle->work.goal[0] - particle->pos[0]) / 30.0f;
    particle->pos[1] += (particle->work.goal[1] - particle->pos[1]) / 30.0f;
    particle->pos[2] += (particle->work.goal[2] - particle->pos[2]) / 30.0f;
    angle = particle->rot[2] + 0.1f;
    particle->rot[2] = angle;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    particle->rot[2] = angle;
}

void Particle_InitMotion(Particle *particle) {
    Vec4 default_color = D_00354D70;
    f32 target_scale;

    particle->timer = 0x3C;
    Vector_Copy(particle->color, default_color.vec);
    particle->work.motion.speed = particle->scale[0];
    particle->work.motion.accel = particle->scale[1];
    particle->work.motion.spin = particle->rot[2];
    particle->work.motion.cos_pitch = cosf(particle->rot[0]);
    particle->work.motion.sin_pitch = sinf(particle->rot[0]);
    particle->work.motion.cos_yaw = cosf(particle->rot[1]);
    particle->work.motion.sin_yaw = sinf(particle->rot[1]);
    target_scale = particle->scale[2];
    particle->scale[1] = target_scale;
    particle->scale[0] = target_scale;
    particle->sub_state = 1;
}

INCLUDE_ASM(Particle_UpdateMotion);
