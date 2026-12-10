/* Actor camera vector synchronization helpers. */
#include "common.h"
#include "core/game_loop_d.h"
#include "game/core.h"
#include "game/math.h"
#include "actor.h"

void game_loop_d_sync_actor_saved_camera(void) {
    ActorCtrl *slot;
    u16 active_count;
    s32 i;

    active_count = stage_control->active_slots;
    slot = active_actor_slots;
    if (active_count != 0) {
        for (i = active_count; i != 0; i--) {
            if (!(((GameLoopDActorModel *)slot->actor->data)->flags & 8)) {
                slot->target_pos = D_001F5900;
                slot->target_rot = game_camera_rot;
                Vector_Copy(slot->target_a, D_001F5900);
                Vector_Copy(slot->cam_rot, game_camera_rot);
            }

            slot++;
        }
    }
}

void game_loop_d_sync_actor_camera(void) {
    ActorCtrl *slot;
    u16 active_count;
    s32 i;

    active_count = stage_control->active_slots;
    slot = active_actor_slots;
    if (active_count != 0) {
        for (i = active_count; i != 0; i--) {
            slot->target_pos = game_camera.pos;
            slot->target_rot = game_camera.rot;
            Vector_Copy(slot->target_a, game_camera.pos);
            Vector_Copy(slot->cam_rot, game_camera.rot);
            slot++;
        }
    }
}
