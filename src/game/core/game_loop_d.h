/* Actor camera vector synchronization helpers. */
#ifndef ER_CORE_GAME_LOOP_D_H
#define ER_CORE_GAME_LOOP_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x1E4]; /* 0x000 */
    u16 flags; /* 0x1E4 */
} GameLoopDActorModel;

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    u16 active_slots; /* 0x04 */
} GameLoopDStageControl;

extern f32 D_001F5900[];
extern Camera game_camera;
extern f32 game_camera_rot[];
extern GameLoopDStageControl *stage_control;
#endif
