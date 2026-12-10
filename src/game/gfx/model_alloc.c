/* Model part node arena allocation, transform reset, and OMD file loader entry. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include "sdk/stdio.h"
#include "actor.h"
#include "game/gfx.h"

u8 *Model_AllocPartNodes(u8 *arena_ptr, ModelInstance *model) {
    sceVu0FVECTOR default_color = { 128.0f, 128.0f, 128.0f, 255.0f };
    u32 unaligned;

    (void)default_color;
    unaligned = (u32)arena_ptr & 0xF;
    if (unaligned != 0) {
        arena_ptr += 0x10 - unaligned;
    }

    model->bones = (Bone *)arena_ptr;
    arena_ptr += model->part_count * sizeof(Bone);

    return arena_ptr;
}

void Model_ResetTransform(ModelInstance *model) {
    model->pos[0] = 0.0f;
    model->pos[1] = 0.0f;
    model->pos[2] = 0.0f;
    model->pos[3] = 1.0f;
    model->rot[0] = 0.0f;
    model->rot[1] = 0.0f;
    model->rot[2] = 0.0f;
    model->rot[3] = 1.0f;
}

u8 *Model_LoadOmdFile(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf(D_003540E0);

        return buf;
    }

    return func_001038F8(buf, model, skip_alloc);
}
