/* The spells' homing step, the actor the camera aims at, and the hit test against actors and the
   player. */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "include_asm.h"

s32 Spell_SteerToTarget(Spell *spell) {
    f32 target[4];

    memset(target, 0, sizeof(target));
    target[3] = 1.0f;
    if (((spell->flags & 0x300) >> 8) == 1 && spell->target == NULL) {
        return 1;
    }

    if (spell->timer < (u32)spell->max_timer) {
        if (((spell->flags & 0x300) >> 8) == 2) {
            Vector_Copy(target, game_camera.pos);
        } else {
            Vector_Copy(target, spell->target->actor->pos);
            target[1] -= spell->target->actor->height * 0.5f;
        }

        Effect_TurnToward(spell->pos, spell->rot, target, PI / (f32)spell->meta->turn_rate);
        if (!(spell->sub_timer & 0x40)) {
            spell->sub_timer |= 0x40;
        }
    }

    return 0;
}

ActorCtrl *Spell_FindAimedActor(f32 *out_dist) {
    f32 target[4];
    f32 pitch;
    f32 yaw;
    f32 pitch_off;
    f32 yaw_off;
    f32 best_dist;
    f32 dist;
    ActorCtrl *actor;
    s32 best;
    s32 i;

    best = -1;
    i = 0;
    memset(target, 0, sizeof(target));
    best_dist = 1e9f;
    target[3] = 1.0f;
    for (; i < D_0035C370; i++) {
        actor = D_0034C320[i];
        Vector_Copy(target, actor->actor->pos);
        target[1] -= actor->actor->height * 0.5f;
        Effect_AimAngles(game_camera.pos, target, &pitch, &yaw);
        pitch_off = (f32)fabs((f64)(pitch - game_camera.rot[0]));
        pitch_off = (PI < pitch_off) ? TWO_PI - pitch_off : pitch_off;
        yaw_off = (f32)fabs((f64)(yaw - game_camera.rot[1]));
        yaw_off = (PI < yaw_off) ? TWO_PI - yaw_off : yaw_off;
        if (!(PI / 8.0f < pitch_off) && !(PI / 4.0f < yaw_off)) {
            dist = Vec_Distance3D(game_camera.pos, actor->actor->pos) - actor->actor->radius;
            if (dist < best_dist) {
                best_dist = dist;
                best = i;
            }
        }
    }

    if (out_dist != NULL) {
        *out_dist = best_dist;
    }

    if (best == -1) {
        return NULL;
    }

    return D_0034C320[best];
}

INCLUDE_ASM(func_0017C738);
