/* Model stalker and sentinel behavior states, dodge checks, and beam helpers. */
#ifndef ER_MODEL_MODEL_BEHAV_H
#define ER_MODEL_MODEL_BEHAV_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad00[0x10]; /* 0x00 */
    f32 step_height; /* 0x10 */
    u8 anim_a; /* 0x14 */
    u8 anim_b; /* 0x15 */
} ModelBehavDodgeCfg;

typedef struct ModelBehavBeam {
    u8 pad00[0x4C]; /* 0x00 */
    f32 alpha; /* 0x4C */
    f32 pos[4]; /* 0x50 */
    f32 pad60; /* 0x60 */
    f32 yaw; /* 0x64 */
} ModelBehavBeam;

extern f32 arena_center_pos[];
extern f32 D_0032FE30[];
extern f32 D_0032FE58[];
#endif
