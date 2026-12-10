/* The barrier spell's update while the barrier lasts, and its sparkle. */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/ring.h"
#include "include_asm.h"

void func_00198218(Spell *spell) {
    Vec4 color;
    PlayerRenderWork *render_work;
    f32 alpha;

    render_work = &player_render_work;
    color = D_00355D10;
    if (render_work->aura_timer_c >= 0x6CC) {
        color.vec[0] = 8.0f;
        color.vec[1] = 8.0f;
        color.vec[2] = 4.0f;
        effect_w33_c_spawn_camera_flash(
                color.vec, (f32)(0x708 - render_work->aura_timer_c) / 60.0f);
    }

    if (render_work->aura_timer_c < 0x3C) {
        alpha = (f32)spell->timer / 60.0f;
        color.vec[0] = 8.0f;
        color.vec[1] = 8.0f;
        color.vec[2] = 4.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (((game_frame_counter + 16) & 0x1F) == 0) {
        func_00198368();
    }

    if (player_render_work.aura_timer_c > 0) {
        spell->timer = 2;
    }
}

INCLUDE_ASM(func_00198368);
