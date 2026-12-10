/* Winged map object initialization (0x0014C840 - 0x0014C964). */
#include "common.h"
#include "map/map_w49_e.h"
#include "actor.h"

extern void entity_act_c_set_bone_channel_mask_range(
        ModelInstance *actor, s32 start_bone, s32 end_bone, s32 mask);
extern void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
extern s32 map_w31_b_select_action(MapW49ECtrl *ctrl);
extern void map_w31_b_set_action(MapW49ECtrl *ctrl, void *action_fn);
extern void map_w31_b_move_forward_step(MapW49ECtrl *ctrl, ModelInstance *actor);
extern void mapobj_winged_on_damage(MapW49ECtrl *ctrl, s32 param);
extern void mapobj_winged_on_hit(MapW49ECtrl *ctrl);
extern void mapobj_winged_update(MapW49ECtrl *ctrl, ModelInstance *actor);

void map_w49_e_winged_init(MapW49ECtrl *ctrl) {
    ModelInstance *actor;

    ctrl->hover_height = D_003599D4;
    ctrl->hover_speed = D_003599D8;
    ctrl->wing_mode = -1;
    ctrl->track_target = 0;
    ctrl->aim_yaw = 0;
    ctrl->aim_pitch = 0;
    ctrl->sub_mode = 0;
    ctrl->wing_phase = 0;
    ctrl->on_update = mapobj_winged_update;
    ctrl->on_hit_a = mapobj_winged_on_hit;
    ctrl->on_hit_b = mapobj_winged_on_hit;
    ctrl->on_damage = mapobj_winged_on_damage;
    actor = ctrl->actor;
    actor->clip_dist = 700.0f;
    entity_act_c_set_bone_channel_mask_range(actor, 0, 1, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x15, 0x18, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1A, 0x1D, 2);
    entity_set_part_flag(ctrl->actor, 6, 4);
    entity_set_part_flag(ctrl->actor, 7, 4);
    ctrl->actor->bones[0x19].skip_anim = 1;
    ctrl->actor->bones[0x14].skip_anim = 1;
    ctrl->actor->bones[4].skip_anim = 1;
    ctrl->status_flags |= 8;
    map_w31_b_select_action(ctrl);
    map_w31_b_set_action(ctrl, map_w31_b_move_forward_step);
}
