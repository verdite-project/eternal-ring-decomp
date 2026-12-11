/*
 * func_0012C360 (0x12C360): near 28 of 32.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0012C360.headers.diff.
 */
#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/entity.h"

Spell *func_0012C360(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *rot) {
    SpellParams *params;
    ActorAttack *attack;
    Spell *spell;

    if (ctrl->part_vals[2] != 0) {
        return NULL;
    }
    attack = &ctrl->actor->data->attacks[attack_idx];
    D_0035B978.bit_index = ctrl->bit_index;
    params = SPELL_DEF(effect_id);
    spell = effect_w29_b_spawn_spell(params->spell_id, pos, rot, (s32)attack, D_0035B978.word);
    if (spell != NULL) {
        spell->meta = params;
    }
    return spell;
}
