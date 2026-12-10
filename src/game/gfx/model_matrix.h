/* Model instance transform matrices, point lighting structs, and Euler/VU0 builders. */
#ifndef ER_GFX_MODEL_MATRIX_H
#define ER_GFX_MODEL_MATRIX_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "actor.h"
#include "game/math.h"

#define MODEL_PI 3.1415927f
#define MODEL_TWO_PI 6.2831855f
#define WRAP_ANGLE(angle)                                                                    \
    (((angle) + MODEL_PI) - (f32)(s32)(((angle) + MODEL_PI) / MODEL_TWO_PI) * MODEL_TWO_PI - \
            MODEL_PI)

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 (pos[3] = light radius) */
    sceVu0FVECTOR color; /* 0x10 */
} ModelPointLight;

extern sceVu0FMATRIX D_001F57C0;
extern sceVu0FMATRIX D_001FF100;
extern sceVu0FMATRIX D_001FF140;
extern f32 game_camera_rot[];
#endif
