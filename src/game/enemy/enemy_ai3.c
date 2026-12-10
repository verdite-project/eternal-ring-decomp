/* Enemy debug menu idle callback and shockwave pool update loop. */
#include "common.h"
#include "enemy/enemy_ai.h"
#include "game/enemy.h"

void enemy_debug_menu_noop(void) {}

void shockwave_update_all(void) {
    s32 remaining;
    ShockwaveEffect *wave;

    remaining = 0x1F;
    wave = D_00205B70;
    do {
        remaining -= 1;
        if (wave->active_id != 0) {
            D_003306E8[wave->type](wave);
            wave->timer -= 1;
            if (wave->timer == 0) {
                wave->active_id = 0;
            }
        }

        wave++;
    } while (remaining >= 0);
}
