/* Spell slot lookup and owner binding helpers. */
#include "common.h"
#include "item/item_menu.h"
#include "game/item.h"
#include "actor.h"

Spell *menu_spell_find_matching_slot(Spell *spell) {
    Spell *slot;
    s32 i;
    u32 faction;
    u32 team;

    slot = menu_spell_slots;
    team = spell->flags & 0xFF;
    faction = (spell->flags & 0x300) >> 8;
    for (i = 0; i < 0x200; i++, slot++) {
        u32 slot_faction;

        if (slot->active == 0) {
            continue;
        }

        if (spell == slot) {
            continue;
        }

        slot_faction = (slot->flags & 0x300) >> 8;
        if (slot_faction != faction) {
            continue;
        }

        if (slot->spell_id != spell->spell_id) {
            continue;
        }

        if (slot_faction == 1 || (slot->flags & 0xFF) == team) {
            return slot;
        }
    }

    return NULL;
}

void menu_spell_bind_owner(Spell *spell) {
    switch ((spell->flags & 0x300) >> 8) {
    case 1:
        spell->owner = NULL;
        break;
    case 2:
        spell->owner = &active_actor_slots[spell->flags & 0xFF];
        break;
    default:
        spell->owner = NULL;
        break;
    }
}

void menu_spell_noop_b(void) {}
