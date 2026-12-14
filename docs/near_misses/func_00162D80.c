/*
 * func_00162D80 (0x162D80): near 21 of 42, retail's length.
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
    Bone *bone;

    zeros = 0;
    i = 0;
    count = model->part_count;
    if (count != 0) {
        bone = model->bones;
        do {
            if (bone->hidden != 0 && !PartInRangeInline(model, bone->hidden)) {
                return;
            }
            if (bone->hidden == 0 || bone->hidden >= model->part_count) {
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
