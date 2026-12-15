/* Aura spell update. Fourteen differences in 77 words. */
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
    PlayerRenderWork *render_work;
    f32 angle;
    s32 i;

    render_work = &player_render_work;
    for (i = 0; i < 6; i++) {
        angle = PI - (f32)(render_work->aura_timer_d & 0xFF) * TWO_PI * (1.0f / 256.0f);
        angle += (f32)i / 6.0f * TWO_PI;
        if (angle > PI) {
            angle -= TWO_PI;
        } else if (angle < -PI) {
            angle -= -TWO_PI;
        } else {
            angle -= 0.0f;
        }

        AuraSpell_SpawnGlow(spell, angle, 1.0f);
    }

    if (player_render_work.aura_timer_d > 0) {
        spell->timer = 2;
    }
}
