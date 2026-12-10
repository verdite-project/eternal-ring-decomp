/* Script-driven entity hit and burst handlers (part 1: 0x0013B218 - 0x0013B268). */
#include "common.h"
#include "script/script_behav.h"
#include "actor.h"

extern s32 effect_push_step_primary(ScriptBehavCtrl *ctrl, s32 anim_base);
extern s32 effect_burst_run(ScriptBehavCtrl *ctrl, ModelInstance *actor);
extern s32 entity_w31_d_queue_step_handler(ScriptBehavCtrl *ctrl, void *handler);
extern void func_0013A490(ScriptBehavCtrl *ctrl);
extern void func_0013AFC8(ScriptBehavCtrl *ctrl);

void script_behav_hit_return_a(ScriptBehavCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_0013AFC8);
    }
}

void script_behav_burst_run(ScriptBehavCtrl *ctrl, ModelInstance *actor) {
    effect_burst_run(ctrl, actor);
}

void script_behav_hit_return_b(ScriptBehavCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 0x11) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_0013A490);
    }
}
