/* The spell nearest to a point among one team's spells. */
#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"

Spell *Spell_FindNearestOfTeam(Spell *self, f32 *pos, s32 team, f32 *out_dist) {
    Spell *spell;
    f32 best_dist;
    f32 dist;
    s32 best;
    s32 i;

    best = -1;
    spell = menu_spell_slots;
    best_dist = 1e7f;
    for (i = 0; i < 0x200; i++, spell++) {
        if (spell->active != 0 && self != spell && ((spell->flags & 0x300) >> 8) == team &&
                effect_w45_a_is_special_spell(spell->spell_id) == 0) {
            dist = Vec_Distance3D(pos, spell->pos);
            if (dist < best_dist) {
                best_dist = dist;
                best = i;
            }
        }
    }

    *out_dist = best_dist;
    if (best == -1) {
        return NULL;
    }

    return &menu_spell_slots[best];
}
