/* Effect-driven orb linked-entity and child ring helpers (part 7: 0x00153428 - 0x001534D8). */
#include "common.h"
#include "effect/effect_behav.h"
#include "actor.h"
#include "game/ring.h"

extern s32 entity_w41_b_has_entity_id(ActorCtrl *ctrl, s32 entity_id);
extern s32 enemy_w44_i_count_active_spawns(ActorCtrl *ctrl);

void effect_orb_set_linked_param(ActorCtrl *ctrl, f32 value) {
    BoneFxHandle *linked = ACTOR_WORK(ctrl, ActorWorkSpawn)->sub.linked;

    if (linked != NULL) {
        linked->unk_64 = value;
    }
}

void effect_orb_update_child_rings(ActorCtrl *ctrl) {
    s32 param = (s32)D_003302C0[enemy_w44_i_count_active_spawns(ctrl)];
    ActorCtrl *node = ctrl->child;

    while (node != NULL) {
        if (entity_w41_b_has_entity_id(node, 0x30) != 0 && !(node->flags & 0x80)) {
            ring_update_prompt_param(node->voice_id, param, D_0035BFE0);
        }

        node = node->sibling;
    }
}
