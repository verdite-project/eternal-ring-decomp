/*
 * func_00155CA8 (0x155CA8): near 2 of 140.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/entity.h"

void func_00155CA8(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorWorkWalk *work = ACTOR_WORK(ctrl, ActorWorkWalk);
    Bone *bone;
    s32 i;

    Actor_ResetAnimPose(actor);
    work->active_flag = 0;
    work->aim_head_flag = 0;
    work->sub_cooldown = 0;
    work->stance_flag = 0;
    work->track_target = 0;
    work->walk_timer = 0;
    work->aggro_flag = 0;
    work->target_yaw = 0;
    work->turn_count = 0;
    enemy_wyvern_set_action(ctrl, enemy_wyvern_action_idle);
    for (i = 0; i < 7; i++) {
        bone = &actor->bones[i + 12];
        bone->skip_anim = 1;
        if (i + 12 == 18) {
            D_01ADE598[i] = 90.0f;
        } else {
            bone = &actor->bones[i + 12];
            bone++;
            D_01ADE598[i] = sqrtf(bone->local_pos[0] * bone->local_pos[0] + bone->local_pos[1] * bone->local_pos[1] +
                                  bone->local_pos[2] * bone->local_pos[2]);
        }
    }
    entity_set_part_flag(ctrl->actor, 0xB, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x19, 0x26, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x29, 0x2B, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x13, 0x16, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x27, 0x28, 8);
    work->track_target = 1;
    ctrl->on_hit_a = enemy_wyvern_update_death;
    ctrl->on_update = func_00156890;
    ctrl->on_hit_b = enemy_wyvern_update_death;
    ctrl->on_damage = enemy_w46_d_wyvern_takeoff_step;
    ctrl->on_default_mode = enemy_wyvern_check_hit_range;
    ctrl->on_check_guard = enemy_wyvern_on_hit;
    ctrl->on_alert = enemy_wyvern_on_collide;
    ctrl->sight_range = 1e12f;
    ctrl->actor->bones[23].skip_anim = 1;
    ctrl->actor->bones[24].skip_anim = 1;
    entity_w31_d_queue_step_handler(ctrl, enemy_w37_j_wyvern_sweep_step);
}
