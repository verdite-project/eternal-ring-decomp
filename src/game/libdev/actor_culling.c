#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/ui.h"

void Ui_DrawGreyPulse(s32 enabled) {
    s32 alpha;

    if (enabled != 0) {
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 2);
        alpha = 0x80 - (s16)(game_work_state.status_timers[2] % 0x80);
        if (alpha >= 0x41) {
            alpha = 0x80 - alpha;
        }

        Sprite_DrawFullscreenQuad(0xA0, 0xA0, 0xA0, alpha);
    }
}

void Actor_ApplyHitDamage(ActorCtrl *ctrl) {
    ctrl->health -= (ctrl->hit_damage < ctrl->health) ? ctrl->hit_damage : ctrl->health;
}

s32 Actor_UpdateCulling(ActorCtrl *slot) {
    f32 diff[4];
    ModelInstance *actor;
    f32 dist_sq;
    ActorCallbackFn callback;

    actor = slot->actor;
    Vector_Subtract(diff, actor->pos, game_camera.pos);
    dist_sq = diff[0] * diff[0] + diff[2] * diff[2];
    if (actor->radius > 400.0f) {
        return 0;
    }

    if (actor->range_sq > 1.0f && actor->range_sq < dist_sq) {
        if (!(actor->flags & 0x40)) {
            callback = slot->unk_E0;
            if (callback != NULL) {
                callback(slot);
            }
        }

        actor->flags |= 0x43;

        return 1;
    }

    if (actor->model_index == 0xFFFF) {
        return 1;
    }

    if (stage_model_slots[actor->model_index].flags & 0x20) {
        actor->flags |= 0x20;

        return 1;
    }

    actor->flags &= 0xFFDF;
    if (actor->flags & 0x40) {
        callback = slot->on_in_range;
        if (callback != NULL) {
            callback(slot);
        }
    }

    actor->flags &= 0xFFBC;

    return 0;
}
