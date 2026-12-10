#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/entity.h"

void Actor_AttachChild(ActorCtrl *parent, ActorCtrl *child) {
    ActorCtrl *node;

    if (parent->child == NULL) {
        parent->child = child;

        return;
    }

    for (node = parent->child; node->sibling != NULL; node = node->sibling) {
        if (node == child || node->child == child) {
            return;
        }
    }

    if (node != child) {
        node->sibling = child;
    }
}

INCLUDE_ASM(func_00131930);
INCLUDE_ASM(func_00131D40);
