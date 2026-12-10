/* Wind zone controller think callback and enemy debug menu init. */
#include "enemy/enemy_ops.h"
#include "actor.h"
#include "game/enemy.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void func_001577C0(WindZoneCtrl *wind);
extern void func_00157B60(EnemyDebugMenu *menu);

void wind_zone_think(WindZoneCtrl *wind, ModelInstance *actor) {
    if (entity_w31_d_get_step_handler(wind) == wind_zone_setup) {
        actor->rot[2] = 0.0f;
        actor->rot[0] = 0.0f;
        actor->rot[1] = (D_0035C138 * PI) / 180.0f;
    }

    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x1000) {
        entity_w31_d_queue_step_handler(wind, func_001577C0);
    }
}

void enemy_debug_menu_init(void) {
    enemy_debug_menu_set_state(&enemy_debug_menu, (EnemyDebugMenuFn)func_00157B60);
}
