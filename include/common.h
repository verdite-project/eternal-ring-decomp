/* Constants and macros shared by the game sources. */
#ifndef COMMON_H
#define COMMON_H

#include "types.h"

#define TRUE 1
#define FALSE 0

#define ABS(x) ((x) >= 0 ? (x) : -(x))

#define PI 3.1415927f
#define TWO_PI 6.2831855f
#define HALF_PI 1.5707964f
/* Degrees to radians; folds to the retail constant for whole-degree angles */
#define DEG_TO_RAD(deg) ((deg) * (PI / 180.0f))
#define RAD_TO_DEG 57.29578f /* 180 / PI, rounded; 180.0f / PI folds one bit off */
#define FLT_MAX 3.4028235e38f
#define FLT_EPSILON 1.1920929e-7f
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define KILOGRAMS_TO_POUNDS 2.2046 /* a double */
/* 1 / 2^31: scales rand() (0..0x7FFFFFFF) to 0..1 */
#define RAND_SCALE (1.0f / 2147483648.0f)

/* Calls fn as the type ret (*)params. For a call that retail compiled with no prototype of fn
   in scope, so the caller assumed a return value the function does not have (implicit int);
   fn keeps its one true prototype. The cast through void (*)(void) is the one function-pointer
   conversion compilers do not warn about. */
#define CALL_UNPROTOTYPED(ret, fn, params) ((ret(*) params)(void (*)(void))(fn))

/* One bit per actor slot. The save image holds 100 stage rows of 32 bytes. */
typedef u8 StageEntitySpawnFlags[100][32];

/* A vector as one record, so that it can be copied and initialised by assignment. */
typedef struct {
    f32 vec[4];
    /* 16-byte aligned like sceVu0FVECTOR: copies are lq/sq */
} __attribute__((aligned(16))) Vec4;

/* Copies a 16-byte aligned f32[4] as one quadword (lq/sq). */
#define VEC4_COPY(dst, src) (*(Uint128 *)(dst) = *(Uint128 *)(src))

typedef struct {
    f32 pos[4];
    f32 rot[4];
    /* 16-byte aligned like the sceVu0FVECTOR views of game_camera */
} __attribute__((aligned(16))) Camera;

/* The camera's position and rotation. */
extern Camera game_camera;

/* A camera anchor set by the event scripts and kept in the save data: two vectors, whether it
   is active and its mode. */
typedef struct {
    f32 vec0[4];
    f32 vec1[4];
    s32 active_flag;
    u8 mode_flag;
    u8 pad_25[0x1B];
} CameraAnchor;

/* The camera anchor in use and the copy that script_op_apply_camera_anchor restores. */
extern CameraAnchor save_camera_anchor;
extern CameraAnchor save_camera_anchor_backup;
#endif
