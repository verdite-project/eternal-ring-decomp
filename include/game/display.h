/* The game's two GS double buffers, which the display code swaps each frame. */
#ifndef ER_GAME_DISPLAY_H
#define ER_GAME_DISPLAY_H

#include "common.h"
#include "sdk/libgraph.h"

/* context 1 and context 2 (sceGsDBuff in sdk/libgraph.h) */
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
#endif
