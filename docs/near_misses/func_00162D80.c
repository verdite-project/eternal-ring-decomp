#include "common.h"
#include "actor.h"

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
            if (bone->hidden != 0 && bone->hidden >= model->part_count) {
                return;
            }
            if (value == 0 || bone->hidden >= model->part_count) {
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
