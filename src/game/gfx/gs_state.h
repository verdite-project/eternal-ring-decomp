/* GS register state packet submission helpers. */
#ifndef ER_GFX_GS_STATE_H
#define ER_GFX_GS_STATE_H

#include "common.h"

void GsState_SetTexA(s32 ta0, s32 aem, s32 ta1);
void GsState_SetFogColor(s32 red, s32 green, s32 blue);

extern u32 D_01ADD9D0[];
extern u32 D_01ADDA50[];
#endif
