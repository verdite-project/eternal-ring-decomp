/* Spell slot allocation and init table dispatch. */
#include "common.h"
#include "game/core.h"
#include "effect/effect_w29_b.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/effect.h"

Spell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, ActorAttack *attack, u32 flags) {
    s32 slot_id;
    Spell *spell;

    spell = Spell_AllocSlot(&slot_id);
    if (spell == NULL) {
        menu_spell_noop_b();
    } else {
        u16 active_id;

        Memory_ZeroWords(spell, 0x28);
        active_id = slot_id;
        spell->spell_id = spell_id;
        spell->flags = flags;
        spell->attack = attack;
        spell->active = active_id;
        spell->se_slot = -1;
        menu_spell_bind_owner(spell);
        Vector_Copy(spell->pos, pos);
        Vector_Copy(spell->rot, rot);
        effect_w29_b_dispatch_init(spell);

        return spell;
    }
}

void effect_w29_b_dispatch_init(Spell *spell) {
    D_0034BB30[spell->spell_id](spell);
}
