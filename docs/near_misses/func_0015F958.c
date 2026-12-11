/*
 * func_0015F958 (0x15F958): near 80 of 244.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "particle.h"
#include "game/effect.h"

void func_0015F958(Particle *particle) {
    ParticleWorkOrb *orb;
    f32 left[4];
    f32 right[4];
    f32 height;
    s32 slot;
    EffectOrbSlot *self;

    orb = PARTICLE_WORK(particle, ParticleWorkOrb);
    height = -140.45 - (f32)(150 - particle->timer);
    slot = orb->slot;
    self = &D_00210BB0[slot];
    left[0] = -80.0f;
    self->pos[1] -= 1.0f;
    left[1] = height;
    right[0] = 80.0f;
    left[2] = 275.668f;
    right[1] = height;
    right[2] = 275.668f;
    right[3] = 1.0f;
    left[3] = 1.0f;
    if (slot < 3) {
        if (slot != 0 && D_00210BB0[0].active) {
            func_00163368(self, &D_00210BB0[0]);
        }

        if (orb->slot != 1 && D_00210BB0[1].active) {
            func_00163368(&D_00210BB0[orb->slot], &D_00210BB0[1]);
        }

        if (orb->slot != 2 && D_00210BB0[2].active) {
            func_00163368(&D_00210BB0[orb->slot], &D_00210BB0[2]);
        }

        if (particle->timer != 0) {
            self = &D_00210BB0[orb->slot];
            self->pos[0] += (left[0] - self->pos[0]) / (f32)particle->timer;
            self = &D_00210BB0[orb->slot];
            self->pos[1] += (left[1] - self->pos[1]) / (f32)particle->timer;
            self = &D_00210BB0[orb->slot];
            self->pos[2] += (left[2] - self->pos[2]) / (f32)particle->timer;
        }
    } else {
        if (slot != 3 && D_00210BB0[3].active) {
            func_00163368(self, &D_00210BB0[3]);
        }

        if (orb->slot != 4 && D_00210BB0[4].active) {
            func_00163368(&D_00210BB0[orb->slot], &D_00210BB0[4]);
        }

        if (orb->slot != 5 && D_00210BB0[5].active) {
            func_00163368(&D_00210BB0[orb->slot], &D_00210BB0[5]);
        }

        if (particle->timer != 0) {
            self = &D_00210BB0[orb->slot];
            self->pos[0] += (right[0] - self->pos[0]) / (f32)particle->timer;
            self = &D_00210BB0[orb->slot];
            self->pos[1] += (right[1] - self->pos[1]) / (f32)particle->timer;
            self = &D_00210BB0[orb->slot];
            self->pos[2] += (right[2] - self->pos[2]) / (f32)particle->timer;
        }
    }

    if (particle->timer == 1) {
        particle->duration = particle->timer;
        particle->timer = 330;
    }
}
