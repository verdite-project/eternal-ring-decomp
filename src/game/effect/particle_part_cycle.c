#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/item.h"

/* Kinds 14 and 17: every interval frames, step the active part of the model on by renumbering
   the part states; end when no part is active. */
void Particle_CycleModelParts(Particle *particle) {
    u8 interval;
    s32 part;
    s32 i;

    interval = PARTICLE_WORK(particle, ParticleWorkPartCycle)->interval;
    if (particle->fade_start != 0) {
        particle->timer = 2;
    }

    if (interval == 0 || game_frame_counter % interval == 0) {
        part = item_w44_c_find_active_part(particle->model);
        if (part == 0x270F) {
            particle->timer = 1;

            return;
        }

        if (PARTICLE_WORK(particle, ParticleWorkPartCycle)->part != part) {
            PARTICLE_WORK(particle, ParticleWorkPartCycle)->part = part;
        } else {
            for (i = 0; i < particle->model->part_count; i++) {
                particle->model->bones[i].hidden =
                        (particle->model->part_count - part + i) % particle->model->part_count;
            }

            PARTICLE_WORK(particle, ParticleWorkPartCycle)->part = part;
        }
    }
}
