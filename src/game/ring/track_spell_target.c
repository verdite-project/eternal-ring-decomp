#include "common.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/item.h"
#include "game/ring.h"

Spell *TrackSpell_FindNearestSpell(Spell *self, s32 team) {
    f32 work_vec[4];
    f32 dist;
    f32 best_dist;
    Spell *spell;
    s32 i;
    s32 found;

    found = -1;
    i = 0;
    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    best_dist = 1000000000.0f;
    for (spell = menu_spell_slots; i < 0x200; i++, spell++) {
        if (spell->active != 0 && team == (spell->flags & 0x300) >> 8 && self != spell &&
                spell->meta != NULL && spell->meta->enabled != 0 &&
                Spell_CheckInView(spell, &dist) == 0 && dist < best_dist) {
            best_dist = dist;
            found = i;
        }
    }

    if (found == -1) {
        return NULL;
    }

    return &menu_spell_slots[found];
}
