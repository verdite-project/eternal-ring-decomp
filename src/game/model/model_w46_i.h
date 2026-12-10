/* Sentinel alert reaction, beam attack state, and beam alpha helper. */
#ifndef ER_MODEL_MODEL_W46_I_H
#define ER_MODEL_MODEL_W46_I_H

#include "common.h"
#include "actor.h"

typedef struct ModelW46IBeam {
    u8 pad00[0x4C]; /* 0x00 */
    f32 alpha; /* 0x4C */
    u8 pad50[0x14]; /* 0x50 */
    f32 yaw; /* 0x64 */
} ModelW46IBeam;

void model_w46_i_sentinel_beam(ActorCtrl *ctrl, ModelInstance *target);
void model_w46_i_sentinel_on_alert(ActorCtrl *ctrl);
s32 model_w46_i_sentinel_set_beam_alpha(ActorCtrl *ctrl, f32 alpha);
#endif
