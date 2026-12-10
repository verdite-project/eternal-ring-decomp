#include "common.h"
#include "actor.h"
#include "game/entity.h"

ActorCtrl *Actor_FindRoot(ActorCtrl *ctrl) {
    ActorCtrl *node;

    if (ctrl == NULL) {
        return NULL;
    }

    for (node = ctrl; node->parent != NULL; node = node->parent) {
    }

    return node;
}
