#include "common.h"
#include "particle.h"
#include "game/effect.h"

void func_001597D0(Particle *particle) {
    particle->flags &= particle->fade_start | ~1;
    particle->sub_state = 1;
    particle->timer = particle->duration;
}
