/* Enemy debug menu SFX parameter editor (0x00158280 - 0x001583EF). */
#ifndef ER_ENEMY_ENEMY_W47_C_H
#define ER_ENEMY_ENEMY_W47_C_H

#include "common.h"
#include "actor.h"

typedef struct EnemyW47CDebugMenu EnemyW47CDebugMenu;
typedef void (*EnemyW47CDebugMenuFn)(EnemyW47CDebugMenu *menu);

struct EnemyW47CDebugMenu {
    void *handler; /* 0x00 */
    s32 initialized; /* 0x04 */
    s32 counter; /* 0x08 */
    s32 selected; /* 0x0C */
    s32 sub_selected; /* 0x10 */
};

extern void enemy_debug_menu_set_state(EnemyW47CDebugMenu *menu, EnemyW47CDebugMenuFn handler);
extern void entity_free_voice(ActorCtrl *ctrl, s32 stop_flag);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern void func_00157B60(EnemyW47CDebugMenu *menu);

extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;

void enemy_w47_c_debug_menu_edit_sfx(EnemyW47CDebugMenu *panel, ActorCtrl *ctrl);
#endif
