/* Model animation timer completion query. */
#include "common.h"
#include "gfx/tex_ops_c.h"
#include "actor.h"

s32 tex_ops_c_is_anim_finished(ModelInstance *model) {
    TexOpsCAnimState *anim = ((TexOpsCAnimState *)model->anim_bank);

    return anim->frame_timer >= anim->headers[anim->active_slot]->duration;
}
