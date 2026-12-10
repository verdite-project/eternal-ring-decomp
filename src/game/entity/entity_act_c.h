/* Entity skeletal animation playback, blending, and keyframe evaluation helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_C_H
#define ER_ENTITY_ENTITY_ACT_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u16 frame_time; /* 0x00 */
    u16 duration; /* 0x02 */
    u8 pad_04[0x0C]; /* 0x04 */
    sceVu0FVECTOR pos; /* 0x10 */
    sceVu0FVECTOR pos_in_tan; /* 0x20 */
    sceVu0FVECTOR pos_out_tan; /* 0x30 */
    sceVu0FVECTOR rot; /* 0x40 */
    sceVu0FVECTOR rot_in_tan; /* 0x50 */
    sceVu0FVECTOR rot_out_tan; /* 0x60 */
    u8 pad_70[0x10]; /* 0x70 */
} EntityActCKeyframe; /* 0x80 */

extern s32 func_0012B540(ModelInstance *actor, s32 channel, s32 anim_id, s32 loop);
void entity_act_c_advance_ctrl_masked(ActorCtrl *ctrl, s32 channel_mask, s32 step_delta);
void entity_act_c_advance_ctrl(ActorCtrl *ctrl, s32 step_delta);
void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 channel_mask);
void entity_act_c_step_ctrl(ActorCtrl *ctrl, void *actor);
s32 entity_act_c_seek_anim(
        ModelInstance *actor, s32 channel, s32 anim_id, u32 target_time, s32 loop);
s32 entity_act_c_try_play_anim(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 loop, f32 blend_speed);
s32 entity_act_c_blend_channels(ActorCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer,
        s16 blend, s32 loop, f32 blend_speed);
s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
s32 entity_act_c_step_blend_and_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
s32 entity_act_c_blend_pose(ModelInstance *actor, s32 channel, s32 anim_id, f32 blend_speed);
#endif
