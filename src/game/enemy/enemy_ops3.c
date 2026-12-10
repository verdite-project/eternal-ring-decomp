/* Wyvern boss hover, descend, and recoil action callbacks. */
#include "enemy/enemy_ops.h"
#include "entity/entity_ops.h"
#include "game/entity.h"
#include "actor.h"

extern s32 func_0012B540(void *actor, s32 channel, s32 anim_id, s32 flags);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void *entity_w31_d_get_step_handler(void *ctrl);

void enemy_wyvern_action_hover(ActorCtrl *ctrl) {
    s32 phase = ACTOR_WORK(ctrl, ActorWorkWalk)->aim_sub_flag;

    switch (phase) {
    case 0:
        phase = 1;
        ACTOR_WORK(ctrl, ActorWorkWalk)->sub_timer = entity_rand_range(0x12C, 0x1A4);
        func_0012B540(ctrl->actor, 2, 0xB, 0);
    /* fallthrough */
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkWalk)->sub_state >
                ACTOR_WORK(ctrl, ActorWorkWalk)->sub_timer) {
            ACTOR_WORK(ctrl, ActorWorkWalk)->sub_state = 0;
            phase += 1;
            ACTOR_WORK(ctrl, ActorWorkWalk)->sub_timer = entity_rand_range(0x14, 0x3C);
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkWalk)->stance_flag == 0) {
            enemy_wyvern_set_action(ctrl, enemy_wyvern_action_descend);

            return;
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkWalk)->aim_sub_flag = phase;
    enemy_wyvern_aim_wing(ctrl, 0x17, 0.0f, 4.0f);
    enemy_wyvern_aim_wing(ctrl, 0x18, 0.0f, 4.0f);
}

void enemy_wyvern_action_descend(ActorCtrl *ctrl) {
    if (entity_act_c_blend_or_play(
                ctrl, 2, 0, ACTOR_WORK(ctrl, ActorWorkWalk)->sub_state, 0x3C, 0.08f, 0) != 0) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_idle);
    }
}

void enemy_wyvern_action_recoil(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkWalk)->aim_sub_flag == 0) {
        if (entity_w31_d_get_step_handler(ctrl) != enemy_wyvern_update_death) {
            entity_play_sfx_1c4(ctrl);
        }

        ACTOR_WORK(ctrl, ActorWorkWalk)->aim_sub_flag += 1;
    }

    if (entity_act_c_blend_or_play(
                ctrl, 2, 0x11, ACTOR_WORK(ctrl, ActorWorkWalk)->sub_state, 0x28, 0.3f, 0) != 0) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_descend);
    }
}
