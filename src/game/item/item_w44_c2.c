/* Effect XZ aiming helper. */
#include "common.h"
#include "particle.h"
#include "game/item.h"
#include "game/math.h"
#include "sdk/math.h"

void item_w44_c_aim_effect_xz(Particle *particle, f32 *target_pos) {
    particle->rot[1] =
            atan2f(-(target_pos[0] - particle->pos[0]), -(target_pos[2] - particle->pos[2]));
    PARTICLE_WORK(particle, ParticleWorkVortex)->radius = Vec_DistanceXZ(target_pos, particle->pos);
}
