/* Multi-part enemy child state check helper (0x0013E838 - 0x0013E8C7). */
#include "common.h"
#include "collision/collision_w47_h.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

s32 collision_w47_h_all_parts_clear(ActorCtrl *ctrl) {
    ActorCtrl *node;

    node = ctrl->parent;
    if (entity_w41_b_has_entity_id(node, 0x11) == 0) {
        return 0;
    }

    node = node->child;
    while (node->sibling != NULL) {
        if (entity_w41_b_has_entity_id(node, 0xF) != 0) {
            if ((node->motion.fields.flags & 0x80) == 0) {
                return 0;
            }

            if (node->unk_6A != 0) {
                return 0;
            }
        }

        node = node->sibling;
    }

    return 1;
}
