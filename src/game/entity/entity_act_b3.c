/* Particle pool clearing helpers (0x00129ED8 - 0x00129F74). */
#include "common.h"
#include "entity/entity_act_b.h"
#include "game/entity.h"
#include "actor.h"
#include "game/core.h"

void entity_act_b_clear_owner_particles(s32 owner_id) {
    Spell *particle;
    s32 remaining;

    particle = menu_spell_slots;
    remaining = 0x1FF;
    do {
        remaining--;
        if (particle->active != 0 && particle->spell_id == owner_id) {
            particle->timer = 0;
            particle->active = 0;
        }

        particle++;
    } while (remaining >= 0);
}

void entity_act_b_clear_particle_pool_b(void) {
    s32 addr;
    s32 end;

    D_0035B81C = 0;
    addr = (s32)memory_work_buf_primary;
    end = addr + 0x12000;
    do {
        Memory_ZeroWords((void *)addr, 0x24);
        addr += 0x90;
    } while (addr < end);
}
