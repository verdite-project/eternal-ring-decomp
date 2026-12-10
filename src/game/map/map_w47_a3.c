/* Map zone C guardian attack A state handler (0x00150C00 - 0x00150D3F). */
#include "common.h"
#include "map/map_w47_a.h"
#include "actor.h"

extern s32 func_00151330(MapW47ACtrl *ctrl, s32 aim_flag);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(MapW47ACtrl *ctrl, s32 channel);
extern s32 entity_act_c_blend_or_play(MapW47ACtrl *ctrl, s32 channel, s32 anim_id, s32 timer,
        s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern void map_w35_i_fire_beam(MapW47ACtrl *ctrl, s32 anim_id, u16 effect_id, s32 attack_idx);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
// match: entity_util.h declares s16 wait_limit, but retail caller passes s32 without narrowing
extern void entity_set_step_state(MapW47ACtrl *ctrl, void *handler, s32 wait_limit);
extern void map_zone_c_guardian_idle(MapW47ACtrl *ctrl);

void map_w47_a_guardian_attack_a(MapW47ACtrl *ctrl, ModelInstance *actor) {
    func_00151330(ctrl, ctrl->step_state != 0);
    switch (ctrl->step_state) {
    case 0:
        ctrl->active_flag = 1;
        func_0012F9C0(ctrl, 3);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        if (entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x14, 0.1f, 0) != 0) {
            if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state += 1;
            }
        }

        break;
    case 2:
        if ((ctrl->step_timer >= 0x79) || (map_w47_a_is_target_in_aim_cone(ctrl) != 0)) {
            map_w35_i_fire_beam(ctrl, 9, 0x97, 0);
            entity_set_step_state(ctrl, map_zone_c_guardian_idle, entity_rand_range(0x14, 0x28));
        }

        break;
    }
}
