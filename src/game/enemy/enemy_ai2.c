/* Enemy debug menu scale, transform, hit state, and pose reset handlers. */
#include "common.h"
#include "enemy/enemy_ai.h"
#include "math/vu0.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

extern f32 entity_ctrl_dist_xz_to_target(ActorCtrl *ctrl);
extern void entity_act_e_dispatch_actor_action(ActorCtrl *ctrl);
extern void func_00157B60(EnemyDebugMenu *menu);

void enemy_debug_menu_edit_scale(
        EnemyDebugPanel *panel, ActorCtrl *ctrl, EnemyDebugTuneData *tune_data) {
    f32 *target;

    target = &tune_data->tune_scale;
    D_00330638[0].target = target;
    D_00330638[1].target = target;
    debug_tune_f32_default(D_00330638, 2);
    ctrl->actor->tune_scale = tune_data->tune_scale;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)func_00157B60);
    }
}

void enemy_debug_menu_edit_transform(EnemyDebugPanel *panel, ActorCtrl *ctrl) {
    enemy_debug_transform = ctrl->target_range;
    enemy_debug_transform.max_angle = (enemy_debug_transform.max_angle * 180.0f) / PI;
    entity_ctrl_dist_xz_to_target(ctrl);
    debug_tune_f32_default(D_00330660, 6);
    ctrl->target_range = enemy_debug_transform;
    ctrl->target_range.max_angle = (enemy_debug_transform.max_angle * PI) / 180.0f;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)func_00157B60);
    }
}

void enemy_debug_menu_edit_hit_state(EnemyDebugPanel *panel, ActorCtrl *ctrl) {
    if (panel->base.initialized == 0) {
        panel->base.selected = 0;
        panel->base.initialized = 1;
    }

    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x20, 0x80,
            &panel->base.selected, 1, 0, 0xA, 1);
    if (panel->base.selected < panel->base.counter && panel->base.selected != 0xA) {
        ctrl->spell_mark = 0;
        panel->base.counter = 0;
    } else {
        ctrl->spell_mark = 0xFFFF;
    }

    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)func_00157B60);
    }
}

void enemy_debug_menu_reset_pose(EnemyDebugPanel *panel, ActorCtrl *ctrl) {
    ModelInstance *actor;

    ctrl->entity_id = 0x17;
    actor = ctrl->actor;
    Vector_Copy(((f32(*)[4])actor->info)[0], actor->pos);
    actor = ctrl->actor;
    Vector_Copy(((f32(*)[4])actor->info)[1], actor->rot);
    actor = ctrl->actor;
    Vector_Copy(((f32(*)[4])actor->info)[2], actor->scale);
    entity_act_e_dispatch_actor_action(ctrl);
    enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)enemy_debug_menu_noop);
}
