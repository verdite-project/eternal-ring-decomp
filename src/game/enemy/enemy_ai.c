/* Enemy debug menu flags and motion parameter editors. */
#include "common.h"
#include "enemy/enemy_ai.h"
#include "game/entity.h"

extern void func_0012F1D8(EnemyDebugEditField *entries, s32 count, s32 *selected, s32 wrap);
extern void func_00157B60(EnemyDebugMenu *menu);

void enemy_debug_menu_edit_flags(
        EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugFlags *flags) {
    u32 index;

    for (index = 0; index < 8U; index++) {
        D_00330458[index].value = &flags->flags[index];
    }

    func_0012F1D8(D_00330458, 7, D_0035C1B8, 1);
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)func_00157B60);
    }
}

void enemy_debug_menu_edit_params(
        EnemyDebugPanel *panel, EnemyDebugCtrl *ctrl, EnemyDebugParamTable *params) {
    s32 selected;
    u32 index;
    EnemyDebugParamGroup *group;

    if (panel->base.initialized == 0) {
        panel->base.selected = 0;
        panel->base.initialized = 1;
    }

    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x200, 0x100,
            &panel->base.selected, 1, 0, 7, 1);
    selected = panel->base.selected;
    group = &params->groups[selected];
    for (index = 0; index < 8U; index++) {
        D_003304C8[index].value = &group->values_a[index];
    }

    for (index = 0; index < 8U; index++) {
        D_003304C8[7 + index * 2].value = &group->pairs[index].low;
        D_003304C8[8 + index * 2].value = &group->pairs[index].high;
    }

    func_0012F1D8(D_003304C8, 0x13, D_0035C1B8, 0);
    panel->base.selected = selected;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(&panel->base, (EnemyDebugMenuFn)func_00157B60);
    }
}
