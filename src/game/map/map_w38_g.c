/* Hover guardian alert drop and idle step handlers (0x00144308 - 0x0014451F). */
#include "common.h"
#include "core/game.h"
#include "map/map_w38_g.h"
#include "actor.h"

extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern s32 entity_motion_op_b540(void *ctrl, s32 anim_id, s32 flags);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
// match: s32 return matches retail register allocation for ctrl->step_state += 1
extern s32 func_0012F9C0(void *ctrl, s32 channel);
extern void func_00144520(void *ctrl, void *actor);
extern void func_00144718(void *ctrl, void *actor);

void map_w38_g_hover_guard_drop_step(MapW38GCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        ctrl->motion_flags &= ~4;
        actor->pos[1] = ctrl->spawn_pos[1] + 150.0f;
        entity_w31_d_turn_toward_target(ctrl, 1.0f);
        entity_motion_op_b540(actor, 0xC, 0);
        ctrl->push_vel[0] = 0.0f;
        ctrl->push_vel[1] = -D_0035BC88;
        ctrl->push_vel[2] = 0.0f;
        ctrl->push_vel[3] = 0.0f;
        func_0012F9C0(ctrl, 5);
        ctrl->step_state += 1;
        break;
    case 1:
        Vector_Add(actor->pos, actor->pos, ctrl->push_vel);
        ctrl->push_vel[1] += D_0035BC8C;
        if (entity_motion_op_ba30(actor, 0xC) != 0) {
            ctrl->state_flags &= ~0x0002000000000000ULL;
            entity_w31_d_queue_step_handler(ctrl, func_00144520);
        }

        break;
    case 2:
        if ((pad_buttons_held.raw & pad_buttons_pressed & 0x4000) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w38_g_hover_guard_drop_step);
        }

        break;
    }
}

void map_w38_g_hover_guard_idle_step(MapW38GCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0xF, 1, D_00359774);
    if ((*(volatile u32 *)&pad_buttons_held.raw & *(volatile s32 *)&pad_buttons_pressed & 0x1000) !=
            0) {
        entity_w31_d_queue_step_handler(ctrl, func_00144718);
    }

    if ((*(volatile u32 *)&pad_buttons_held.raw & *(volatile s32 *)&pad_buttons_pressed & 0x4000) !=
            0) {
        entity_w31_d_queue_step_handler(ctrl, func_00144520);
    }
}
