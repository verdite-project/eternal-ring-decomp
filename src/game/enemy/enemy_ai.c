/* Enemy debug menu flags and motion parameter editors. */
#include "common.h"
#include "enemy/enemy_ai.h"
#include "game/entity.h"
#include "actor.h"

void enemy_debug_menu_edit_flags(EnemyDebugMenu *panel, ActorCtrl *ctrl, EnemyDebugFlags *flags) {
    u32 index;

    for (index = 0; index < 8U; index++) {
        D_00330458[index].value = &flags->flags[index];
    }

    DebugTune_EditS16(D_00330458, 7, D_0035C1B8, 1);
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(panel, EnemyDebugMenu_RunMainPage);
    }
}

void enemy_debug_menu_edit_params(
        EnemyDebugMenu *panel, ActorCtrl *ctrl, EnemyDebugParamTable *params) {
    s32 selected;
    u32 index;
    EnemyDebugParamGroup *group;

    if (panel->initialized == 0) {
        panel->selected = 0;
        panel->initialized = 1;
    }

    debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x200, 0x100,
            &panel->selected, 1, 0, 7, 1);
    selected = panel->selected;
    group = &params->groups[selected];
    for (index = 0; index < 8U; index++) {
        D_003304C8[index].value = &group->values_a[index];
    }

    for (index = 0; index < 8U; index++) {
        D_003304C8[7 + index * 2].value = &group->pairs[index].low;
        D_003304C8[8 + index * 2].value = &group->pairs[index].high;
    }

    DebugTune_EditS16(D_003304C8, 0x13, D_0035C1B8, 0);
    panel->selected = selected;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(panel, EnemyDebugMenu_RunMainPage);
    }
}
