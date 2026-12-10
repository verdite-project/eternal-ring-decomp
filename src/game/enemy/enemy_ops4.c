/* Wyvern wing aim and swim movement helpers. */
#include "enemy/enemy_ops.h"
#include "actor.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_aim_bone_clamped_deg(
        ModelInstance *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
// match: retail caller passes only ($a0, $f12), leaving $a1 from caller context
extern f32 entity_actor_yaw_turn_step(ModelInstance *actor, f32 dist);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);

void enemy_wyvern_aim_wing(ActorCtrl *ctrl, s32 bone_idx, f32 offset_y, f32 scale) {
    f32 pos[4];
    void *cfg;
    f32 *target_pos;

    if (bone_idx == 0x17) {
        cfg = D_00330360;
    } else {
        cfg = D_00330370;
    }

    target_pos = ctrl->target_pos;
    pos[0] = target_pos[0];
    pos[1] = target_pos[1] + offset_y;
    pos[2] = target_pos[2];
    pos[3] = 0.0f;
    entity_aim_bone_clamped_deg(ctrl->actor, bone_idx, 0xB, pos, cfg, scale);
}

void enemy_wyvern_reset_swim(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkWalk)->aim_head_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkWalk)->active_flag = 0xE;
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_cooldown = 0;
}

s32 enemy_wyvern_step_swim(ActorCtrl *ctrl, s32 unused, s32 sync_sub) {
    ModelInstance *actor = ctrl->actor;
    s8 step = ACTOR_WORK(ctrl, ActorWorkWalk)->aim_head_flag;
    s32 timer = ACTOR_WORK(ctrl, ActorWorkWalk)->sub_cooldown + 1;
    u16 bone_state = actor->bones[0].frame_timer;
    s8 anim = ACTOR_WORK(ctrl, ActorWorkWalk)->active_flag;
    s32 anim_u8;
    s32 turn_ok;
    s32 done;

    if (step == 0) {
        anim = 0x12;
        if (entity_actor_yaw_turn_step(actor, 1.0f) > 0.0f) {
            anim = 0xE;
        }

        ACTOR_WORK(ctrl, ActorWorkWalk)->active_flag = anim;
        step = 1;
    }

    anim_u8 = (u8)anim;
    if (sync_sub != 0) {
        entity_act_c_blend_or_play(ctrl, 1, anim_u8, timer, 0xA, 0.25f, 0);
    }

    turn_ok = 1;
    done = 0;
    if (entity_act_c_blend_or_play(ctrl, 0, anim_u8, timer, 0xA, 0.25f, 0) != 0) {
        if (bone_state == 0x14) {
            func_0012F9C0(ctrl, 2);
        } else if (actor->bones[0].frame_timer >= 0x15) {
            turn_ok = 0;
        }

        if (entity_act_c_is_anim_finished(actor, 0, anim) != 0) {
            func_0012F9C0(ctrl, 2);
            timer = 0;
            step = 0;
            done = 1;
        }
    }

    if (turn_ok != 0) {
        entity_w31_d_turn_toward_target(ctrl, D_0035C128);
    }

    ACTOR_WORK(ctrl, ActorWorkWalk)->aim_head_flag = step;
    ACTOR_WORK(ctrl, ActorWorkWalk)->sub_cooldown = timer;

    return done;
}
