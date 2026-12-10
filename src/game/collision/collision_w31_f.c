/* Collision entity part mask and animation channel helpers (0x0013D440 - 0x0013D4CC). */
#include "common.h"
#include "collision/collision_w31_f.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);

void collision_w31_f_init_parts(ActorCtrl *ctrl) {
    entity_set_part_flag(ctrl->actor, 2, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x25, 0x2A, 2);
}

void collision_w31_f_set_track_flag(ActorCtrl *ctrl, s32 track_flag) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = track_flag;
}

void collision_w31_f_set_sub_mode(ActorCtrl *ctrl, s32 sub_mode) {
    ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = sub_mode;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
}

u8 collision_w31_f_get_anim_channel(ActorCtrl *ctrl) {
    return ctrl->actor->channel_anims[1];
}

s32 collision_w31_f_is_channel_anim_finished(ActorCtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;

    return entity_act_c_is_anim_finished(actor, 1, actor->channel_anims[1]);
}
