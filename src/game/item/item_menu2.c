/* Spell damage application helpers for actors and player. */
#include "common.h"
#include "item/item_menu.h"
#include "game/libdev.h"
#include "actor.h"
#include "game/item.h"
#include "game/entity.h"
#include "game/effect.h"

s32 menu_spell_apply_actor_damage(Spell *spell, ActorCtrl *actor_slot, f32 power_scale) {
    s32 spell_faction;
    s32 is_player_cast;
    s32 damage;

    is_player_cast = 0;
    spell_faction = (spell->flags & 0x300) >> 8;
    if (spell_faction == 1) {
        effect_w29_b_init_player_target(spell->attack, &spell_damage_attacker_buf);
        is_player_cast = 1;
    } else if (spell_faction == 2) {
        effect_w29_b_init_actor_target(spell->attack, &spell_damage_attacker_buf, actor_slot);
    }

    effect_w29_b_init_actor_target(spell->attack, &spell_damage_target_buf, actor_slot);
    Damage_CalcAgainstActor();
    damage = (s32)((f32)craft_preview_result.damage * power_scale);
    actor_slot->hit_damage += damage;
    Actor_DispatchStatusEffects(actor_slot, craft_preview_result.event_flags);
    if (is_player_cast != 0) {
        actor_slot->player_damage += damage;
    }

    return (u32)damage > 0;
}

s32 menu_spell_apply_player_damage(Spell *spell, ActorCtrl *attacker, f32 power_scale) {
    s32 spell_faction;
    s32 damage;

    spell_faction = (spell->flags & 0x300) >> 8;
    if (spell_faction == 1) {
        effect_w29_b_init_player_target(spell->attack, &spell_damage_attacker_buf);
    } else if (spell_faction == 2) {
        effect_w29_b_init_actor_target(spell->attack, &spell_damage_attacker_buf, attacker);
    }

    effect_w29_b_init_player_target(spell->attack, &spell_damage_target_buf);
    Damage_CalcAgainstPlayer();
    damage = (s32)((f32)craft_preview_result.damage * power_scale);
    game_work_state.pending_damage += damage;

    return (u32)damage > 0;
}
