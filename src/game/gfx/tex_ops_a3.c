/* Guarded animation pack binding wrapper. */
#include "common.h"
#include "gfx/tex_ops_a.h"

u8 *tex_ops_a_bind_anim_pack_guarded(
        s32 guard_flag, u8 *data, TexOpsAModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(guard_flag, data) != 0) {
        printf(D_003541C8);

        return data;
    }

    return func_00112D30(data, model, relocate);
}
