/* Player/unit AI action states, alert scanning, and debug movement helpers. */
#ifndef ER_PLAYER_PLAYER_OPS_H
#define ER_PLAYER_PLAYER_OPS_H

#include "common.h"
#include "core/game.h"
#include "game/math.h"
#include "model/model_ops.h"
#include "actor.h"

typedef union {
    u64 raw;
    struct {
        u32 flags_lo;
        s16 wait_timer;
        u16 flags_hi;
    } parts;
} PlayerActionFlags;

typedef struct {
    u8 pad00[0x1A2]; /* 0x000 */
    u16 init_hp; /* 0x1A2 */
} PlayerActorData;
#endif
