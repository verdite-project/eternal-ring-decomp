/* Map creature AI state machines and locomotion helpers. */
#ifndef ER_MAP_MAP_OPS_H
#define ER_MAP_MAP_OPS_H

#include "common.h"
#include "actor.h"

typedef struct {
    ModelInstance *actor;
    u8 pad_04[4];
    s8 hit_flag_a;
    s8 hit_flag_b;
    u8 pad_0A[4];
    s8 phase;
    s8 alt_flag;
    s32 submerge_timer;
    u8 pad_14[0x14];
    s32 swim_step;
    s32 swim_timer;
    f32 target_yaw;
    s32 turn_flag;
    u8 pad_38[0x28];
    u8 hit_mode;
    u8 pad_61[0x0B];
    s16 step_timer;
    s16 step_state;
    union {
        u64 flags;
        struct {
            s32 flags_low;
            s16 wait_limit;
        } wait;
    } mode;
    u8 pad_78[0x48];
    void *on_cleanup;
    void *on_hit_a;
    void *on_hit_b;
    void *on_die;
    u8 pad_D0[0x60];
    s32 target_kind;
    u8 pad_134[0x22];
    s8 move_slot;
} MapEntityCtrl;

void map_stalker_alloc_voice(MapEntityCtrl *ctrl);
void map_stalker_action_init(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_stalker_action_emerge(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_stalker_action_chase(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_stalker_action_wait(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_stalker_cleanup(MapEntityCtrl *ctrl);
void map_stalker_on_hit(MapEntityCtrl *ctrl);
void map_stalker_on_die(MapEntityCtrl *ctrl, s32 param);
void map_stalker_action_submerge(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_stalker_set_phase(MapEntityCtrl *ctrl, s8 phase);
s8 map_stalker_get_phase(MapEntityCtrl *ctrl);
void map_stalker_reset_swim(MapEntityCtrl *ctrl);
void map_guardian_action_idle(MapEntityCtrl *ctrl);
void map_guardian_branch_lunge(MapEntityCtrl *ctrl);
void map_guardian_branch_approach(MapEntityCtrl *ctrl);
void map_guardian_branch_patrol(MapEntityCtrl *ctrl);
void map_guardian_branch_guard(MapEntityCtrl *ctrl);
void map_guardian_action_approach(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_guardian_action_lunge(MapEntityCtrl *ctrl, ModelInstance *actor);
void map_guardian_cleanup(MapEntityCtrl *ctrl);
void map_guardian_on_hit(MapEntityCtrl *ctrl);
s32 map_guardian_check_transitions(MapEntityCtrl *ctrl);
void map_guardian_play_idle(MapEntityCtrl *ctrl);
s32 map_guardian_check_wait(MapEntityCtrl *ctrl);

extern f32 D_0035996C;
extern f32 D_00359970;
extern f32 D_00359974;
extern f32 D_00359978;
extern f32 D_0035BDE4;
extern f32 D_0035BDE8;
extern s16 D_001FFB06[];
extern f32 D_00359984;
extern f32 D_00359988;
extern f32 D_003599A8;
extern f32 D_003599AC;
extern f32 D_003599B0;
extern f32 D_0035BE00;
extern f32 D_0035BE04;
extern f32 D_0035BE08;
extern f32 D_0035BE0C;
extern f32 D_0035BE10;
#endif
