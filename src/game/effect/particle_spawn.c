#include "common.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/item.h"
#include "game/math.h"

void *Particle_Spawn(s32 model, s32 type, f32 *pos, f32 *rot, void *scale, void *color) {
    Particle *particle;
    s32 i;

    particle = &memory_work_buf_primary[D_0035C1BC];
    for (i = 0; i < 0x200; i++) {
        if (particle->active == 0) {
            break;
        }

        particle++;
        if (particle >= &memory_work_buf_primary[0x200]) {
            particle = memory_work_buf_primary;
        }
    }

    if (i >= 0x200) {
        return NULL;
    }

    D_0035C1BC = i;
    Memory_ZeroWords(particle, 0x24);
    particle->active = i + 1;
    particle->type = type;
    particle->model = &entity_model_slots[model];
    Vector_Copy(particle->pos, pos);
    Vector_Copy(particle->rot, rot);
    Vector_Copy(particle->scale, scale);
    Vector_Copy(particle->color, color);
    item_w44_c_copy_block64(&effect_particle_params, &particle->duration);
    particle->flags = particle->spawn_flags;
    particle_dispatch_init(particle);

    return particle;
}
