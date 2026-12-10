#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"

INCLUDE_ASM(func_0019F440);

s32 TrackSpell_CheckTargetHit(Spell *spell) {
    f32 work_vec[4];
    f32 dist;
    Spell *target;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    target = SPELL_AS(spell, SpellTargetSpell)->target_spell;
    if (spell->timer < 0x3D || spell->timer >= 0x2D0) {
        return 1;
    }

    if (target == NULL) {
        return 1;
    }

    if (target->active == 0) {
        SPELL_AS(spell, SpellTargetSpell)->target_spell = NULL;

        return 1;
    }

    if (func_0017D408(target, &dist) != 0) {
        SPELL_AS(spell, SpellTargetSpell)->target_spell = NULL;

        return 1;
    }

    dist = Vec_Distance3D(spell->pos, target->pos);
    if (dist <= spell->meta->radius_a + target->meta->radius_a) {
        return 2;
    }

    return 0;
}
