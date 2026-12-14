/* Particle pool update loop. */
#include "common.h"
#include "item/item_w44_h.h"
#include "game/item.h"

void item_w44_h_update_particles(void) {
    s32 remaining;
    ItemW44HParticle *particle;

    remaining = 0x7FF;
    particle = menu_particle_pool;
    do {
        remaining--;
        if (particle->active_id != 0) {
            D_00349680[particle->type](particle);
            particle->timer--;
        }

        particle++;
    } while (remaining >= 0);
}
