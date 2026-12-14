/*
 * func_001BA920 (0x1BA920): near 16 (src/game/player/player_frame.c).
 * Best attempt so far, kept for reference; not part of the build.
 */
#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/libdev.h"
#include "game/math.h"
#include "include_asm.h"

INCLUDE_ASM(func_001BA038);

void func_001BA848(void) {
    if (game_work_state.damage_flash > 0x10) {
        Sprite_DrawFullscreenQuad(0xFF, 0, 0, (4 - (game_work_state.damage_flash & 3)) * 0x18);
    } else {
        Sprite_DrawFullscreenQuad(0xFF, 0, 0, game_work_state.damage_flash * 4);
    }

    game_camera.rot[0] +=
            (f32)game_work_state.damage_flash * sin_cos_table[(game_work_state.damage_flash & 3) << 10] * 0.001f;
    game_work_state.damage_flash--;
}

void func_001BA920(s32 draw) {
    s32 phase;
    s32 level;

    if (game_work_state.clock_pause_b == 0) {
        phase = (s16)(game_work_state.status_timers[0] % 0x80);
        level = phase;
        if (phase >= 0x41) {
            level = 0x80 - phase;
        }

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
