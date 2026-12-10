/* Map beholder hit and extra reaction callbacks. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"

extern s32 entity_play_sfx_1c4(MapBehavCtrl *ctrl);
extern s32 effect_push_step_primary(MapBehavCtrl *ctrl, s32 anim_base);
extern f32 entity_act_h_rand_signed_range_f32(f32 base_val, f32 range_val);
extern s32 entity_w31_d_queue_step_handler(MapBehavCtrl *ctrl, void *handler);
extern void map_w46_a_beholder_hover_step(MapBehavCtrl *ctrl, ModelInstance *actor);

void map_beholder_on_hit(MapBehavCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->hover_vel_x += entity_act_h_rand_signed_range_f32(D_0035BDB8, D_0035BDBC);
        ctrl->hover_vel_y += entity_act_h_rand_signed_range_f32(D_0035BDB8, D_0035BDBC);
    } else {
        ctrl->hover_vel_x *= D_0035BDC0;
        ctrl->hover_vel_y *= D_0035BDC0;
    }

    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w46_a_beholder_hover_step);
    }
}

void map_beholder_on_extra(MapBehavCtrl *ctrl) {
    entity_play_sfx_1c4(ctrl);
}
