#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/math.h"
#include "sdk/string.h"

INCLUDE_ASM(func_001893E0);

void LobSpell_AimArc(Spell *spell) {
    f32 ratio;
    f32 angle;

    ratio = (f32)(Vec_DistanceXZ(effect_camera_spawn_pos, spell->pos) * 0.75) * 0.294f /
            (SPELL_WORK(spell, SpellWorkFall)->move_speed *
                    SPELL_WORK(spell, SpellWorkFall)->move_speed);
    if (ratio > 1.0f) {
        angle = PI / 4;
    } else {
        angle = asinf(ratio) * 0.5f;
    }

    SPELL_WORK(spell, SpellWorkFall)->vel_y =
            -SPELL_WORK(spell, SpellWorkFall)->move_speed * sinf(angle);
    SPELL_WORK(spell, SpellWorkFall)->move_speed =
            SPELL_WORK(spell, SpellWorkFall)->move_speed * cosf(angle);
}
