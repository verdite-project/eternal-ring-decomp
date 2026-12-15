/* Effect beam hit trigger callbacks. */
#include "effect/effect_ops.h"
#include "actor.h"
#include "game/effect.h"

s32 Beam_StartAttackOnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    (void)damage;
    effect_beam_start_attack(ctrl);

    return WEAPON_HIT_DAMAGE;
}

s32 effect_beam_on_trigger_b(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
    (void)spell;
    (void)hit_info;
    effect_beam_start_attack(ctrl);

    return 1;
}
