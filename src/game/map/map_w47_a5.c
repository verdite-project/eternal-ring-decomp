/* Splash FX spawn helper (0x00152778 - 0x001527AF). */
#include "common.h"
#include "map/map_w47_a.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/map.h"

void map_w47_a_spawn_splash_fx(ActorCtrl *ctrl, ModelInstance *actor) {
    // match: preserves retail 0x10-byte stack frame slot at 0x0($sp) and jal epilogue
    f32 unused_pos[4];

    (void)ctrl;
    Shockwave_Spawn(2, actor->pos, actor->rot, (s32)D_0035BF70, D_0035BF68, D_0035BF6C);
}
