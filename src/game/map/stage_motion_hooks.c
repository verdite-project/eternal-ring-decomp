#include "common.h"
#include "actor.h"
#include "include_asm.h"

INCLUDE_ASM(func_00126A78);
INCLUDE_ASM(func_00126CA0);

void Stage_SpinProps(void) {
    ModelInstance *prop;
    s32 i;

    for (i = 0; i < 16; i++) {
        prop = &stage_prop_model_slots[i + 0x35];
        prop->rot[1] += 0.005f;
        if (PI < prop->rot[1]) {
            prop->rot[1] -= TWO_PI;
        }

        if (prop->rot[1] < -PI) {
            prop->rot[1] += TWO_PI;
        }
    }
}
