/* Aura spell update. Eight differences in 77 words. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game_work.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

void func_0019B6D0(Spell *spell) {
    AuraTimerSlot slot = AURA_ORBITER;
    f32 angle;
    s32 i;

    for (i = 0; i < 6; i++) {
        const PlayerRenderWork *render_work = &player_render_work;

        /* Pointer addition keeps the per-frame phase read separate from the final timer test. */
        angle = PI - (f32)(*(render_work->aura_timers + slot) & 0xFF) * TWO_PI * (1.0f / 256.0f);
        angle += (f32)i / 6.0f * TWO_PI;
        angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);

        AuraSpell_SpawnGlow(spell, angle, 1.0f);
    }

    if (player_render_work.aura_timers[AURA_ORBITER] > 0) {
        spell->timer = 2;
    }
}
