#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "include_asm.h"

INCLUDE_ASM(func_001BA038);
INCLUDE_ASM(func_001BA848);

/* The poison wobble, run while status_timers[0] lasts: the timer's 128-frame cycle rolls the
   camera near both ends of each half, takes 2 HP at the two peaks and, when draw is set, tints
   the screen by the level. */
void Player_PoisonWobble(s32 draw) {
    s32 phase;
    s32 level;

    if (game_work_state.clock_pause_b == 0) {
        phase = (s16)(game_work_state.status_timers[0] % 0x80);
        level = (phase >= 0x41) ? 0x80 - phase : phase;
        if (level >= 0x39) {
            game_camera.rot[0] += (f32)level * sin_cos_table[(level % 4) << 10] * 0.0001f;
            if (phase == 0x40) {
                game_work_state.cur_hp -= 2;
                if (game_work_state.cur_hp <= 0) {
                    game_work_state.cur_hp = 0;
                }
            }
        }

        if (level < 8) {
            game_camera.rot[0] += (f32)(0x40 - level) * sin_cos_table[(level % 4) << 10] * 0.0001f;
            if (phase == 1) {
                game_work_state.cur_hp -= 2;
                if (game_work_state.cur_hp <= 0) {
                    game_work_state.cur_hp = 0;
                }
            }
        }

        if (draw != 0) {
            Sprite_DrawFullscreenQuad(0, 0xA0, 0, level);
        }
    }
}
