/*
 * func_0017C738 (0x17C738): exact, blocked by rule (two function-pointer casts).
 * Kept for reference; not part of the build. Needs func_0017C738.headers.diff;
 * func_0017C738.md says why it cannot land as it is.
 */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"

#include "game/collision.h"
#include "game_work.h"
typedef s32 (*SpellHitTestFn)(Spell *spell, ActorCtrl *target);
extern SpellHitTestFn D_0034BB20[];
#define SPELL_HIT_INFO ((SpellHitInfo *)0x70000000)

s32 func_0017C738(Spell *spell, s32 param, f32 scale) {
    SpellHitTestFn *test;
    ActorCtrl **slot;
    ActorCtrl *ctrl;
    s32 owner;
    s32 test_idx;
    s32 faction;
    s32 result;
    s32 hit;
    s32 guard;
    s32 hurt;
    s32 i;

    result = 0;
    test_idx = (param == 0x80) ? 0 : param >> 2;
    owner = spell->flags & 0xFF;
    faction = (spell->flags & 0x300) >> 8;
    if (faction == 0) {
        return 0;
    }

    for (i = 0; i < D_0035C370; i++) {
        ctrl = D_0034C320[i];
        if (effect_w33_c_is_actor_hit(spell, ctrl) != 0) {
            continue;
        }

        hit = D_0034BB20[test_idx](spell, ctrl);
        if (ctrl->on_alert != NULL && ctrl->sight_range >= COLLISION_DISTANCE) {
            ((void (*)(ActorCtrl *, Spell *, SpellHitInfo *))ctrl->on_alert)(ctrl, spell, SPELL_HIT_INFO);
        }

        if (hit == 0) {
            continue;
        }

        if (faction != 1 && (faction != 2 || owner == ctrl->bit_index)) {
            continue;
        }

        if (ctrl->on_check_guard != NULL) {
            Vector_Copy(SPELL_HIT_INFO, spell->pos);
            Vector_Copy(SPELL_HIT_INFO->pos, effect_last_spawn_pos);
            SPELL_HIT_INFO->spell_id = spell->spell_id;
            guard = ((s32 (*)(ActorCtrl *, Spell *, SpellHitInfo *))ctrl->on_check_guard)(ctrl, spell, SPELL_HIT_INFO);
            if (guard == 0) {
                continue;
            }
        } else {
            guard = 1;
        }

        if (param == 2) {
            spell->target = ctrl;
        }

        if (guard == 1 && ctrl->part_vals[7] <= 0) {
            effect_w33_c_mark_actor_hit(spell, ctrl);
            if (menu_spell_apply_actor_damage(spell, ctrl, scale) != 0) {
                ctrl->mark_expired |= param;
                ctrl->unk_63 = spell->spell_id;
            }

            result |= 0x200;
        } else {
            result |= 0x100;
        }

        if (param == 2) {
            break;
        }
    }

    if (faction == 1 && param == 2) {
        return result;
    }

    if (effect_w33_c_is_player_hit(spell) != 0) {
        return result;
    }

    player_actor_slot.active = 1;
    if (D_0034BB20[test_idx](spell, &player_actor_slot) == 0) {
        return result;
    }

    effect_w33_c_mark_player_hit(spell);
    if (menu_spell_apply_player_damage(spell, (s32)spell->owner, scale) != 0) {
        player_render_work.pad_F0[1] |= param;
    }

    result |= 1;
    if (param == 2) {
        spell->target = &player_actor_slot;
    }

    return result;
}
