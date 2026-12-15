/* Static animation pack binding helper. */
#include "common.h"
#include "core/core_w28_a.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

u8 *core_w28_a_bind_anim_pack_static(u8 *data, ModelInstance *model) {
    CoreW28AAnimPackHeader *pack;
    CoreW28AAnimPackHeader *pack_loop;
    u8 *cursor;
    u32 i;

    i = 0;
    pack = (CoreW28AAnimPackHeader *)data;
    cursor = data;
    pack_loop = (CoreW28AAnimPackHeader *)cursor;
    cursor += sizeof(CoreW28AAnimPackHeader);
    cursor += pack->anim_count * sizeof(CoreW28AAnimPackEntry);
    model->anim_bank = &D_002044E0;
    /* retail called it with no prototype in scope, so as returning int */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(
            &D_002044E0, sizeof(AnimBank) / sizeof(u32));
    if (pack->anim_count != 0) {
        do {
            i++;
            cursor = ModelAnim_BindStaticClip(cursor, model);
        } while (i < pack_loop->anim_count);
    }

    return cursor;
}
