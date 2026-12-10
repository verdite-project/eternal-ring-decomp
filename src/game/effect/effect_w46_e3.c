/* Spell target slot binding by faction (0x0017D328 - 0x0017D393). */
#include "common.h"
#include "effect/effect_w46_e.h"
#include "game/item.h"
#include "actor.h"
#include "game/effect.h"

void effect_w46_e_bind_spell_target(Spell *spell) {
    switch ((s32)((spell->flags & 0x300) >> 8)) {
    case 0:
        break;
    case 1:
        spell->target = Spell_FindAimedActor(NULL);
        break;
    case 2:
        spell->target = &player_actor_slot;
        break;
    case 3:
        break;
    }
}
