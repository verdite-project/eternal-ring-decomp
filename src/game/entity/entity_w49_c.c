/* Entity root-tree nearest peer lookup helper (0x0012E428 - 0x0012E488). */
#include "common.h"
#include "entity/entity_w49_c.h"
#include "actor.h"
#include "game/entity.h"

static inline ActorCtrl *entity_w49_c_find_root(ActorCtrl *ctrl) {
    // match: volatile prevents CSE from caching root->parent in $v1 across the loop
    volatile ActorCtrl *root;

    if (ctrl == NULL) {
        return NULL;
    }

    root = ctrl;
    while (root->parent != NULL) {
        root = root->parent;
    }

    return (ActorCtrl *)root;
}

ActorCtrl *entity_w49_c_find_nearest_peer(ActorCtrl *ctrl, f32 max_dist) {
    ActorCtrl *root;
    ActorCtrl *nearest;

    root = entity_w49_c_find_root(ctrl);
    nearest = NULL;
    if (root != NULL) {
        nearest = entity_find_nearest_peer_node(ctrl, root, &max_dist);
    }

    return nearest;
}
