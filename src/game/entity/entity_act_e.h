/* Entity target initialization and debug sound/transform/menu helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_E_H
#define ER_ENTITY_ENTITY_ACT_E_H

#include "common.h"

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u8 motion_id;    /* 0x0A */
} EntityActEActorData;

typedef struct {
    u8 pad_00[0x90];           /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    f32 scale[4];              /* 0x0B0 */
    u8 pad_C0[0x54];           /* 0x0C0 */
    f32 extra_y;               /* 0x114 */
    f32 extra_z;               /* 0x118 */
    EntityActEActorData *data; /* 0x11C */
} EntityActEActor;

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 flags;       /* 0x0C */
} EntityActEHitInfo;

typedef struct {
    EntityActEActor *actor; /* 0x000 */
    u16 entity_id;          /* 0x004 */
    u8 pad_06[2];           /* 0x006 */
    s8 play_flag;           /* 0x008 */
    u8 pad_09[7];           /* 0x009 */
    s32 sound_index;        /* 0x010 */
    u8 pad_14[0x46];        /* 0x014 */
    u8 flags;               /* 0x05A */
    u8 pad_5B[9];           /* 0x05B */
    s16 health;             /* 0x064 */
    u8 pad_66[8];           /* 0x066 */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0xA0];        /* 0x070 */
    f32 target_a[4];        /* 0x110 */
    f32 target_b[4];        /* 0x120 */
    f32 *target_a_ptr;      /* 0x130 */
    f32 *target_b_ptr;      /* 0x134 */
} EntityActECtrl;

typedef struct {
    s32 field_id; /* 0x00 */
    s32 *target;  /* 0x04 */
    s32 step;     /* 0x08 */
    s32 min_val;  /* 0x0C */
    s32 max_val;  /* 0x10 */
} EntityActESoundField;

typedef struct {
    u8 pad_00[4]; /* 0x00 */
    f32 *target;  /* 0x04 */
    f32 step;     /* 0x08 */
    f32 min_val;  /* 0x0C */
    f32 max_val;  /* 0x10 */
} EntityActETuneField;

extern f32 game_camera[];
extern f32 player_tilt_angle[];
extern EntityActESoundField D_0032FB98[];
extern EntityActETuneField entity_tuner_fields[];
extern f32 D_00359228;
extern f32 D_0035922C;
extern f32 D_00359230;
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern s32 D_0035B9B8;
extern s32 D_0035B9BC;
extern s32 D_0035B9C0;
extern s32 D_0035B9C4;
extern f32 D_0035C490;
extern f32 D_0035C494;
extern f32 D_0035C498;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern f32 entity_rand_range_f32(f32 min_val, f32 max_val);
extern s32 debug_adjust_s32(u16 buttons, u16 inc_mask, u16 dec_mask, s32 *target, s32 step, s32 min_val, s32 max_val, s32 wrap);
extern void debug_tune_f32_default(EntityActETuneField *entries, s32 count);
extern void entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void func_00131930(EntityActECtrl *ctrl, EntityActEActor *actor, u16 entity_id);
extern void func_00132278(EntityActECtrl *ctrl);
extern void func_001325E8(EntityActECtrl *ctrl, EntityActEActor *actor);
extern s32 func_00132938(EntityActECtrl *ctrl);
extern void func_00132A08(EntityActECtrl *ctrl, EntityActEActor *actor);
extern void sound_ops_a_play_se_simple(s32 sfx_id, s32 packed_param);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void entity_act_e_init_targets(EntityActECtrl *ctrl);
void entity_act_e_dispatch_actor_action(EntityActECtrl *ctrl);
void entity_act_e_deactivate(EntityActECtrl *ctrl);
void entity_act_e_init_health(EntityActECtrl *ctrl);
void entity_act_e_debug_motion_stub(EntityActECtrl *ctrl, EntityActEActor *actor);
void entity_act_e_debug_sound_test(EntityActECtrl *ctrl);
void entity_act_e_debug_transform_tuner(EntityActECtrl *ctrl, EntityActEActor *actor);
s32 entity_act_e_debug_enter_cam(EntityActECtrl *ctrl);
s32 entity_act_e_debug_enter_menu(EntityActECtrl *ctrl, EntityActEHitInfo *hit);
void entity_act_e_sync_entity_id(EntityActECtrl *ctrl, EntityActEActor *actor);

#endif
