/* Player/unit parent alert notification and hit handler callbacks. */
#include "player/player_ops.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/player.h"

void player_alert_parent(ActorCtrl *ctrl, f32 *target_pos) {
    ActorCtrl *parent = ctrl->parent;
    void *handler;

    if (parent == NULL) {
        return;
    }

    handler = entity_w31_d_get_step_handler(parent);
    if (handler != player_motion_idle_blend && handler != player_idle_wait) {
        return;
    }

    if (ACTOR_WORK(parent, ActorWorkLinked)->link.target_pos != target_pos) {
        ACTOR_WORK(parent, ActorWorkLinked)->link.target_pos = target_pos;
        entity_w31_d_queue_step_handler(parent, player_idle_wait);

        return;
    }
}

void player_enable_hit_handler(ActorCtrl *ctrl) {
    ctrl->motion.fields.flags |= 4;
    ACTOR_ACTION_BITS(ctrl) |= (u64)0x8000 << 34;
    ctrl->on_damage = entity_w46_b_on_hit_reset_hp;
    ctrl->on_check_guard = player_record_hit;
}

s32 player_record_hit(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
    s32 slot_idx = Spell_FindStrongestElement(spell);

    (void)hit_info;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[slot_idx] += 1;

    return 1;
}
