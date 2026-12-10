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

typedef struct ActorInfo ActorInfo;
typedef struct ActorData ActorData;
typedef struct ActorCtrl ActorCtrl;
typedef struct AnimBank AnimBank;

/* One instance of a model in the world: an actor's body, a prop or a piece of the stage.
   entity_model_slots and the stage's model, prop and actor slot arrays hold them. */
typedef struct ModelInstance {
    u16 model_id;
    u16 flags;
    u16 part_count;
    u16 mesh_count;
    void *part_defs;
    ActorCtrl *ctrl;
    f32 view_mat[4][4];
    f32 world_mat[4][4];
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 color[4];
    u8 pad_D0[0xC];
    f32 unk_DC;
    Bone *bones;
    AnimBank *anim_bank;
    u16 render_flags;
    u16 flags2;
    u8 *omd_packet_end;
    void *omd_slots;
    void *op2_extra;
    void *hmd_data;
    ActorInfo *info;
    u32 vmd_count;
    void *vmd_data;
    u8 pad_108[8];
    f32 range_sq;
    f32 radius;
    f32 height;
    ActorData *data;
    f32 unk_120;
    f32 height_limit;
    f32 unk_128;
    f32 clip_dist;
    f32 engage_range;
    u8 *alt_packet_end;
    struct ModelInstance *linked_model;
    void *sub_omd_slots;
    void *point_light;
    u8 pad_144[2];
    u8 loop_mask;
    u8 anim_flags;
    u8 channel_anims[8];
    u16 unk_150;
    s16 flash_timer;
    u8 *sub_packet_end;
    u16 model_index;
    u8 pad_15A;
    u8 tex_bank_shifted;
    f32 tune_scale;
    u8 pad_160[0x20];
} ModelInstance;

/* The spawn record of a stage actor (ModelInstance.info). */
struct ActorInfo {
    u8 pad_00[0x20];
    f32 base_scale[4];
    u8 pad_30[6];
    u8 spawn_mode;
    u8 pad_37;
    u16 default_flags2;
    u8 pad_3A[0x34];
    u8 parent_index;
    u8 pad_6F;
    u16 init_param;
};

/* An effect attached to a bone of a model. */
typedef struct {
    u8 pad_00[0x10];
    s32 remove_flag;
    u8 pad_14[0x38];
    f32 unk_4C;
    f32 pos[4];
    u8 pad_60[4];
    f32 unk_64;
} BoneFxHandle;

typedef struct AnimKeyframe AnimKeyframe;

/* The header of one animation clip of an AnimBank. */
typedef struct {
    u8 pad_00[0xC];
    u32 duration;
} AnimClip;

/* The keyframes of one bone in an animation. */
typedef struct {
    u16 keyframe_count;
    u8 pad_02[2];
    u16 part_index;
    u8 pad_06[0x2A];
    AnimKeyframe *keyframes;
    u8 pad_34[0xC];
} AnimTrack;

/* A model's loaded animations (ModelInstance.anim_bank). */
struct AnimBank {
    AnimClip *clips[32];
    AnimTrack *tracks[32];
    u8 clip_count;
    u8 active_slot;
    u16 frame_timer;
    u8 pad_104[0xC];
};
#endif
