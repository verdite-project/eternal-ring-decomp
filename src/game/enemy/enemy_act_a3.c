/* Enemy/particle action callbacks: velocity orientation (0x0015CDB8 - 0x0015CE5B). */
#include "common.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"

void enemy_act_a_orient_from_vel(Particle *particle) {
    ParticleWorkBounce *bounce;
    f32 xz_speed;
    f32 pitch;

    bounce = PARTICLE_WORK(particle, ParticleWorkBounce);
    xz_speed = sqrtf((bounce->vel[0] * bounce->vel[0]) + (bounce->vel[2] * bounce->vel[2]));
    particle->rot[1] = atan2f(bounce->vel[0], bounce->vel[2]);
    pitch = atan2f(-bounce->vel[1], xz_speed);
    particle->rot[0] = pitch;
    if ((bounce->flags & 0x100) == 0) {
        particle->rot[0] = pitch + HALF_PI;
    }
}
