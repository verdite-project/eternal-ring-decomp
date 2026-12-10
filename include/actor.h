#ifndef ER_ACTOR_H
#define ER_ACTOR_H

#include "common.h"

/* One node of a model's hierarchy. A model is an array of them; a model pointer points at
   its first bone. */
typedef struct Bone {
    f32 mat[4][4];
    f32 local_pos[4];
    f32 rot[4];
    f32 scale[4];
    struct Bone *child;
    struct Bone *sibling;
    u8 hidden;
    u8 unk_79;
    u8 pad_7A[2];
    s32 keyframe_idx;
    u8 pad_80[8];
    u8 skip_anim;
    u8 anim_id;
    u8 channel_mask;
    u8 pad_8B;
    u16 frame_timer;
    u8 pad_8E[0x12];
} Bone;
#endif
