#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"

void GameLoop_BeginFrame(void) {
    ActorCtrl *actor;
    s32 n;
    s32 i;
    s16 *timer;

    player_render_work.unk_160 = 0xFF;
    game_work_state.unk_20E = 0;
    player_render_work.unk_F8 = NULL;
    player_render_work.unk_161 = 0;
    game_work_state.unk_282 = game_work_state.unk_28C;
    game_work_state.unk_28C = 0;
    n = stage_control->active_slots;
    actor = active_actor_slots;
    for (i = 0; i < n; i++) {
        actor->unk_63 = 0;
        actor->unk_62 = 0;
        actor->mark_expired = 0;
        actor->unk_60 = 0;
        actor->hit_damage = 0;
        actor->player_damage = 0;
        actor++;
    }

    if (game_work_state.clock_pause_b == 0) {
        timer = game_work_state.status_timers;
        for (i = 7; i >= 0; i--) {
            if (*timer != 0) {
                (*timer)--;
            }

            timer++;
        }

        if (player_render_work.aura_timer_a != 0) {
            player_render_work.aura_timer_a--;
            if (player_render_work.aura_timer_a < 0) {
                player_render_work.aura_timer_a = 0;
            }
        }

        if (player_render_work.aura_timer_b != 0) {
            player_render_work.aura_timer_b--;
            if (player_render_work.aura_timer_b < 0) {
                player_render_work.aura_timer_b = 0;
            }

            if (player_render_work.aura_timer_b == 0) {
                game_loop_d_sync_actor_camera();
            }
        }

        if (player_render_work.aura_timer_c != 0) {
            player_render_work.aura_timer_c--;
            if (player_render_work.aura_timer_c < 0) {
                player_render_work.aura_timer_c = 0;
            }
        }

        if (player_render_work.aura_timer_d != 0) {
            player_render_work.aura_timer_d--;
            if (player_render_work.aura_timer_d < 0) {
                player_render_work.aura_timer_d = 0;
            }
        }
    }

    if (game_work_state.status_timers[3] != 0) {
        for (i = 0; i < 8; i++) {
            game_work_state.elem_power[i] = game_work_state.unk_90[i] * 7 / 10;
        }
    } else {
        for (i = 0; i < 8; i++) {
            game_work_state.elem_power[i] = game_work_state.unk_90[i];
        }
    }
}
