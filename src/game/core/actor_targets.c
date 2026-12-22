#include "common.h"
#include "game/core.h"
#include "game/math.h"
#include "actor.h"

void Actor_SetDistantTargets(void) {
    ActorCtrl *slot;
    u16 active_count;
    s32 i;

    active_count = stage_control->active_slots;
    slot = active_actor_slots;
    if (active_count != 0) {
        for (i = active_count; i != 0; i--) {
            if (!(slot->actor->data->status_resist_mask & 8)) {
                slot->target_pos = actor_distant_target;
                slot->target_rot = game_camera.rot;
                Vector_Copy(slot->target_a, actor_distant_target);
                Vector_Copy(slot->cam_rot, game_camera.rot);
            }

            slot++;
        }
    }
}

void Actor_RestoreCameraTargets(void) {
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
