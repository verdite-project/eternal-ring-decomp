/* Guarded TP2 model file loader entry point. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include "sdk/stdio.h"
#include "actor.h"
#include "game/gfx.h"

u8 *Model_LoadTp2File(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf("Cannot Read TP2 File\n");

        return buf;
    }

    return func_00103598(buf, model, skip_alloc);
}
