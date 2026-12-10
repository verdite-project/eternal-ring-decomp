/* Player spell target hit-check helper (0x001A0148 - 0x001A0203). */
#include "common.h"
#include "player/player_w40_c.h"
#include "sdk/string.h"
#include "game/item.h"
#include "game/math.h"

s32 player_w40_c_check_target_hit(Spell *spell) {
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

    if (Spell_CheckInView(target, &dist) != 0) {
        SPELL_AS(spell, SpellTargetSpell)->target_spell = NULL;

        return 1;
    }

    dist = Vec_Distance3D(spell->pos, target->pos);
    if (dist <= spell->meta->radius_a + target->meta->radius_a) {
        return 2;
    }

    return 0;
}
