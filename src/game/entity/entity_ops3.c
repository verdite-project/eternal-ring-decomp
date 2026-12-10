/* Entity motion, part flag, and direct SFX helpers. */
#include "entity/entity_ops.h"
#include "game/sound.h"
#include "actor.h"

extern s32 func_0012B540(void *actor, s32 channel, s32 anim_id, s32 flags);
extern s32 entity_act_c_seek_anim(
        ModelInstance *actor, s32 channel, s32 anim_id, u32 blend, s32 loop);
extern s32 entity_act_c_try_play_anim(
        ActorCtrl *slot, s32 channel, s32 anim_id, s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *slot, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_step_blend_and_play(
        ActorCtrl *slot, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_act_c_blend_pose(ModelInstance *actor, s32 channel, s32 anim_id, f32 blend_speed);

s32 entity_motion_op_b540(ModelInstance *actor, s32 anim_id, s32 flags) {
    return func_0012B540(actor, 0, anim_id, flags);
}

s32 entity_motion_op_b5f8(ModelInstance *actor, s32 anim_id, s32 blend, s32 loop) {
    return entity_act_c_seek_anim(actor, 0, anim_id, blend, loop);
}

s32 entity_motion_slot_b5f8(ModelInstance *actor, s32 idx, s32 blend) {
    return entity_act_c_seek_anim(
            actor, idx, actor->channel_anims[idx], blend, actor->loop_mask & (1 << idx));
}

s32 entity_motion_primary_b5f8(ModelInstance *actor, s32 blend) {
    return entity_act_c_seek_anim(actor, 0, actor->channel_anims[0], blend, actor->loop_mask & 1);
}

s32 entity_motion_op_b6b0(ActorCtrl *slot, s32 anim_id, s32 blend, f32 blend_speed) {
    return entity_act_c_try_play_anim(slot, 0, anim_id, blend, blend_speed);
}

s32 entity_motion_op_b890(
        ActorCtrl *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 blend_speed) {
    return entity_act_c_blend_or_play(slot, 0, (u8)anim_id, timer, blend, blend_speed, flags);
}

s32 entity_motion_op_b930(
        ActorCtrl *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 blend_speed) {
    return entity_act_c_step_blend_and_play(slot, 0, anim_id, timer, blend, flags, blend_speed);
}

s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id) {
    return entity_act_c_is_anim_finished(actor, 0, anim_id);
}

s32 entity_motion_op_bae0(ModelInstance *actor, s32 anim_id, f32 blend_speed) {
    return entity_act_c_blend_pose(actor, 0, (u8)anim_id, blend_speed);
}

void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag) {
    actor->bones[index].channel_mask = flag;
}

s32 entity_play_sfx(ActorCtrl *slot, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume) {
    return sound_ops_a_play_se_3d(sfx_id, (param_hi << 0x10) | param_lo, slot->actor->pos, volume);
}
