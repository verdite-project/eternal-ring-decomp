/*
 * func_00162D80 (0x162D80): near 31 of 42 (20 after aligning), retail's length.
 * Best attempt so far, kept for reference; not part of the build. Had its three passes.
 */
#include "common.h"
#include "actor.h"

static inline s32 PartInRangeInline(ModelInstance *model, u32 index) {
    return index < model->part_count;
}

void func_00162D80(ModelInstance *model) {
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
