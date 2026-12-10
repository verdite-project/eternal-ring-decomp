/* VMD vertex morph loader/parser and HMD loader entry. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include "sdk/stdio.h"
#include "actor.h"
#include "game/gfx.h"

u8 *Model_LoadVmdFile(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf("Cannot Read VMD File\n");
        model->vmd_data = NULL;

        return buf;
    }

    return Model_ParseVmd(buf, model);
}

u8 *Model_ParseVmd(u8 *data, ModelInstance *model) {
    u32 count = *(u32 *)data;
    u8 *entries = data + 0x10;

    model->vmd_data = entries;
    model->vmd_count = count;

    return entries + (count * 0x10);
}

u8 *Model_LoadHmdFile(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf("Cannot Read HMD File\n");
        model->hmd_data = NULL;

        return buf;
    }

    return func_00103EC8(buf, model);
}
