/* Model LOD packet selection and depth culling helpers. */
#ifndef ER_GFX_TEX_OPS_B_H
#define ER_GFX_TEX_OPS_B_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"

u8 *tex_ops_b_select_lod_packet(ModelInstance *inst);
s32 tex_ops_b_check_depth_cull(ModelInstance *inst);
#endif
