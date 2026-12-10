/* Player stats, ring synthesis, and field actor / script VM runtime operations. */
#ifndef ER_LIBDEV_LIBDEV_OPS_H
#define ER_LIBDEV_LIBDEV_OPS_H

#include "common.h"
#include "core/game.h"
#include "math/vu0.h"
#include "sdk/stdlib.h"
#include "actor.h"

typedef struct {
    s16 damage; /* 0x00 */
    u16 event_flags; /* 0x02 */
    u8 pad_04[0x2C]; /* 0x04 */
} CraftPreviewResult;

typedef struct {
    u16 script_id; /* 0x000 */
    u8 pad_002[0xC4A]; /* 0x002 */
} ScriptVmContext;

extern f32 game_camera[];
extern CraftPreviewResult craft_preview_result;
extern ScriptVmContext script_vm_contexts[24];

s32 actor_update_range_flag(ActorCtrl *slot);
void player_award_enemy_exp(ActorData *data);
#endif
