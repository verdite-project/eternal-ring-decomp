/* Map W46 F flyer swoop and stalker leap behaviors. */
#ifndef ER_MAP_MAP_W46_F_H
#define ER_MAP_MAP_W46_F_H

#include "common.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW46FBone;

typedef struct {
    MapW46FBone bones[32]; /* 0x00 */
} MapW46FModel;

typedef struct {
    u8 pad_00[0x90];     /* 0x00 */
    f32 pos[4];          /* 0x90 */
    f32 rot[4];          /* 0xA0 */
    u8 pad_B0[0x30];     /* 0xB0 */
    MapW46FModel *model; /* 0xE0 */
} MapW46FActor;

typedef struct {
    MapW46FActor *actor; /* 0x000 */
    u8 pad_04[0x04];     /* 0x004 */
    s8 part_flag;        /* 0x008 */
    u8 pad_09[0x07];     /* 0x009 */
    s32 action_timer;    /* 0x010 */
    u8 pad_14[0x1C];     /* 0x014 */
    f32 move_rate;       /* 0x030 */
    u8 pad_34[0x20];     /* 0x034 */
    f32 jump_height;     /* 0x054 */
    u8 pad_58[0x14];     /* 0x058 */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x10];     /* 0x070 */
    f32 home_pos[4];     /* 0x080 */
    f32 vel[4];          /* 0x090 */
    u8 pad_A0[0x10];     /* 0x0A0 */
    f32 gravity;         /* 0x0B0 */
    u8 pad_B4[0x08];     /* 0x0B4 */
    void *step_handler;  /* 0x0BC */
    u8 pad_C0[0x70];     /* 0x0C0 */
    f32 *target_pos;     /* 0x130 */
    f32 *target_rot;     /* 0x134 */
} MapW46FCtrl;

void map_w46_f_patrol_swoop(MapW46FCtrl *ctrl, MapW46FActor *actor);
void map_w46_f_calc_swoop_arc(MapW46FCtrl *ctrl);
void map_w46_f_leap_approach(MapW46FCtrl *ctrl, MapW46FActor *actor);
void map_w46_f_calc_leap_vel(MapW46FCtrl *ctrl);

extern f32 D_0035BCF8;
extern f32 D_0035BD20;
extern f32 D_0035BD24;
extern f32 D_0035BD28;
extern f32 D_0035BD2C;
extern f32 D_0035BD14;
extern f32 D_0035BD18;
extern f32 D_0035BD1C;
extern f32 D_0035BD54;
extern f32 D_0035BD58;
extern f32 D_0035BD5C;
extern f32 D_0035BD6C;
extern f32 D_0035BD74;
extern f32 D_0035BD78;

#endif
