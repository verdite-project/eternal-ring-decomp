/* Map stalker voice allocation helper. */
#include "map/map_ops.h"
#include "actor.h"
#include "game/map.h"

// match: caller passes bone pos and unused float to entity_alloc_voice
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *bone_pos, f32 volume);

void map_stalker_alloc_voice(ActorCtrl *ctrl) {
    entity_alloc_voice(ctrl, 4, 0x7F, ctrl->actor->bones[13].mat[3], 1500.0f);
}
