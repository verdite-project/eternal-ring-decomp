/* Guarded animation pack binding wrapper. */
#include "common.h"
#include "gfx/tex_ops_a.h"
#include "game/gfx.h"

u8 *tex_ops_a_bind_anim_pack_guarded(s32 guard_flag, u8 *data, ModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(guard_flag, data) != 0) {
        printf(D_003541C8);

        return data;
    }

    return ModelAnim_BindPack(data, model, relocate);
}
