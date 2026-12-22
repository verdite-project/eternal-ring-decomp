/* Guarded animation pack binding wrapper. */
#include "common.h"
#include "game/core.h"
#include "sdk/stdio.h"
#include "game/gfx.h"

u8 *ModelAnim_LoadMixFile(const char *filename, u8 *data, ModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(filename, data) != 0) {
        printf("Cannot Read MIX File\n");

        return data;
    }

    return ModelAnim_BindPack(data, model, relocate);
}
