/* GS VRAM page backup/restore, animation guard wrappers, and Hermite vector blending helpers. */
#ifndef ER_GFX_TEX_OPS_A_H
#define ER_GFX_TEX_OPS_A_H

#include "common.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "actor.h"

#define TEX_OPS_A_GIF_MODE ((volatile s32 *)0x10003010)

extern u8 tex_slot_page_bufs[];
extern u8 tex_slot_clut_bufs[];
extern sceGsLoadImage tex_gs_load_image;
#endif
