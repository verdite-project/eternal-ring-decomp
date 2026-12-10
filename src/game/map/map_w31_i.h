/* Map flyer entity movement, callback dispatch, and wing animation helpers. */
#ifndef ER_MAP_MAP_W31_I_H
#define ER_MAP_MAP_W31_I_H

#include "common.h"
#include "actor.h"

typedef void (*MapW31ICallbackFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern u32 game_frame_counter;
extern f32 D_0035BEA8;
extern f32 D_0035BEAC;
extern const f32 D_0035BEB0[];
extern const f32 D_0035BEB4[];
extern s32 D_0035BEB8;
extern s32 D_0035BEBC;
extern u32 D_0035BEC0;
extern f32 D_0035BEC4;
#endif
