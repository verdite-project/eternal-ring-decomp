/*
 * func_0015A6E0 (0x15A6E0): near 36 of 70 (24 after aligning).
 * Best attempt so far, kept for reference; not part of the build. Had its three passes.
 */
#include "common.h"
#include "particle.h"
#include "game/effect.h"

static inline s32 PartInRangeInline(ModelInstance *model, u32 index) {
    return index < model->part_count;
}

static inline void func_00162D80Inline(ModelInstance *model) {
    s32 zeros;
    s32 i;
    s32 count;
    u8 value;
    Bone *bone;

    zeros = 0;
    i = 0;
    count = model->part_count;
    if (count != 0) {
        bone = model->bones;
        do {
            value = bone->hidden;
            if (value != 0 && !PartInRangeInline(model, value)) {
                return;
            }
            if (value == 0 || value >= model->part_count) {
                if (zeros >= 2) {
                    break;
                }
                zeros++;
            }
            i++;
            bone++;
        } while (i < count);
    }

    if (zeros < 2) {
        return;
    }
    for (i = 0; i < model->part_count; i++) {
        model->bones[i].hidden = i;
    }
}

static inline u16 item_w44_c_find_active_partInline(ModelInstance *model) {
    u16 count = model->part_count;
    s32 i = 0;
    u8 *state_ptr;

    if (count != 0) {
        state_ptr = &model->bones->hidden;
        do {
            if (*state_ptr == 1) {
                return i;
            }

            i++;
            state_ptr += sizeof(Bone);
        } while (i < count);
    }

    return 0x270F;
}

void func_0015A6E0(Particle *particle) {
    s32 part;

    particle->sub_state = 0;
    particle->timer = particle->duration;
    func_00162D80Inline(particle->model);
    part = item_w44_c_find_active_partInline(particle->model);
    PARTICLE_WORK(particle, ParticleWorkPartCycle)->part = part;
    if (part == 0x270F) {
        particle->active = 0;
    } else {
        particle->rot[0] = -particle->rot[0];
    }
}
