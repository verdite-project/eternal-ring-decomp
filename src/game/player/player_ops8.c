/* Recursive search for an alerted node in the controller hierarchy. */
#include "player/player_ops.h"
#include "actor.h"
#include "game/player.h"

ActorCtrl *player_find_alert_node(ActorCtrl *node) {
    ActorCtrl *found;

    if (node == NULL) {
        return NULL;
    }

    if (ACTOR_WORK(node, ActorWorkLinked)->phase != 0) {
        return node;
    }

    found = player_find_alert_node(node->child);
    if (found == NULL) {
        found = player_find_alert_node(node->sibling);
    }

    return found;
}
