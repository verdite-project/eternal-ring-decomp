/* Spell hit bitmask helpers for actor and player hits (0x0017D398 - 0x0017D407). */
#include "common.h"
#include "effect/effect_w33_c.h"
#include "actor.h"
#include "game/effect.h"

s32 effect_w33_c_is_actor_hit(Spell *spell, ActorCtrl *actor_slot) {
    u8 bit_idx = actor_slot->bit_index;

    return (SPELL_EXTRA(spell, SpellExtraHits)->hit_bits[bit_idx >> 3] >> (bit_idx & 7)) & 1;
}

void effect_w33_c_mark_actor_hit(Spell *spell, ActorCtrl *actor_slot) {
    u8 bit_idx = actor_slot->bit_index;

    SPELL_EXTRA(spell, SpellExtraHits)->hit_bits[bit_idx >> 3] |= 1 << (bit_idx & 7);
}

u64 effect_w33_c_is_player_hit(Spell *spell) {
    u64 flag_val = SPELL_EXTRA(spell, SpellExtraHits)->hit_bits[7];

    return flag_val >> 7;
}

void effect_w33_c_mark_player_hit(Spell *spell) {
    SPELL_EXTRA(spell, SpellExtraHits)->hit_bits[7] |= 0x80;
}
