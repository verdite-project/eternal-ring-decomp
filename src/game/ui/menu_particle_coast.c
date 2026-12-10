#include "common.h"
#include "game/ui.h"

void MenuParticle_StepDrift(MenuParticle *particle) {
    particle->pos[0] += particle->vel[0];
    particle->pos[1] += particle->vel[1];
    particle->pos[2] += particle->vel[2];
    particle->vel[0] *= 0.99f;
    particle->vel[1] *= 1.01f;
    particle->vel[2] *= 0.99f;
    particle->color[3] -= 2;
}
