#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "sdk/math.h"

void Particle_OrientToVelocity(Particle *particle) {
    ParticleWorkToss *toss = PARTICLE_WORK(particle, ParticleWorkToss);
    f32 xz_speed;
    f32 pitch;

    xz_speed = sqrtf((toss->vel[0] * toss->vel[0]) + (toss->vel[2] * toss->vel[2]));
    particle->rot[1] = atan2f(toss->vel[0], toss->vel[2]);
    pitch = atan2f(-toss->vel[1], xz_speed);
    particle->rot[0] = pitch;
    if ((toss->flags & 0x100) == 0) {
        particle->rot[0] = pitch + HALF_PI;
    }
}
