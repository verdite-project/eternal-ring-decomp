/* Player stats, ring synthesis, and field actor / script VM runtime operations. */
#ifndef ER_LIBDEV_LIBDEV_OPS_H
#define ER_LIBDEV_LIBDEV_OPS_H

#include "common.h"
#include "core/game.h"
#include "game/math.h"
#include "sdk/stdlib.h"
#include "actor.h"
#include "game/libdev.h"

typedef struct {
    u16 script_id; /* 0x000 */
    u8 pad_002[0xC4A]; /* 0x002 */
} ScriptVmContext;

extern ScriptVmContext script_vm_contexts[24];
#endif
