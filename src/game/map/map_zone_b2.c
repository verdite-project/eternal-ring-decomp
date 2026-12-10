/* Map zone B jump effect spawner A (0x001462D8 - 0x0014634F). */
#include "common.h"
#include "map/map_zone_b.h"
#include "actor.h"

extern void *entity_ctrl_spawn_local_effect(
        MapZoneBCtrl *ctrl, u16 effect_id, s32 flag, f32 *local_pos, f32 *rot);
extern void func_0012F9C0(MapZoneBCtrl *ctrl, s32 channel);

void map_zone_b_spawn_jump_fx_a(MapZoneBCtrl *ctrl, ModelInstance *actor, s32 bone_state) {
    if (bone_state == 1) {
        func_0012F9C0(ctrl, 5);
    }

    if (bone_state == 8) {
        entity_ctrl_spawn_local_effect(ctrl, 0x8F, 2, (f32 *)0x17, actor->rot);
    }
}
