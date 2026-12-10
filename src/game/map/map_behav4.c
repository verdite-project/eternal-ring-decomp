/* Map beholder beam spawn and voice allocation helpers. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"

extern void Vector_Add(f32 *out, f32 *vec_a, f32 *vec_b);
// match: retail caller passes extra f32 volume arg ignored by entity_alloc_voice
extern u8 entity_alloc_voice(MapBehavCtrl *ctrl, s32 slot, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(MapBehavCtrl *ctrl, s32 stop_flag);
extern void *func_0012C360(MapBehavCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void entity_w31_a_bone_offset_to_world_neg(
        f32 *out, ModelInstance *actor, s32 bone_idx, u8 *offset);
extern void func_0012EBB0(f32 *out, f32 mat[4][4]);
extern void func_0012F9C0(MapBehavCtrl *ctrl, s32 channel);

void map_beholder_spawn_beam(MapBehavCtrl *ctrl, ModelInstance *actor, s32 play_sfx) {
    f32 offset[4];
    f32 rot[4];

    entity_w31_a_bone_offset_to_world_neg(offset, actor, 2, D_0032FF80);
    Vector_Add(offset, offset, actor->bones[2].mat[3]);
    func_0012EBB0(rot, actor->bones[2].mat);
    if ((func_0012C360(ctrl, 0x93, 0, offset, rot) != NULL) && (play_sfx != 0)) {
        func_0012F9C0(ctrl, 2);
    }
}

void map_beholder_set_voice(MapBehavCtrl *ctrl, s32 slot, f32 volume) {
    entity_free_voice(ctrl, 0);
    entity_alloc_voice(ctrl, slot, 0x7F, ctrl->actor->pos, volume);
}
