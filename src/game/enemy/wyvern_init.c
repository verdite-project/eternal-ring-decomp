#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/entity.h"

void Wyvern_Init(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorWorkWyvern *work = ACTOR_WORK(ctrl, ActorWorkWyvern);
    Bone *bone;
    s32 i;
    BoneAddress address;

    Actor_ResetAnimPose(actor);
    work->swim_anim = 0;
    work->swim_step = 0;
    work->swim_timer = 0;
    work->hit_flag = 0;
    work->track_target = 0;
    work->move_timer = 0;
    work->breath_pitch = 0.0f;
    work->sweep_angle = 0.0f;
    work->turn_count = 0;
    enemy_wyvern_set_action(ctrl, enemy_wyvern_action_idle);
    for (i = 0; i < 7; i++) {
        /* Ordinary indexing adds the bone base first in both address calculations. */
        uptr bone_offset = (i + 12) * sizeof(Bone);

        address.addr = bone_offset + (uptr)actor->bones;
        bone = address.ptr;
        bone->skip_anim = 1;
        if (i + 12 == 18) {
            wyvern_bone_lengths[i] = 90.0f;
        } else {
            address.addr = bone_offset + (uptr)actor->bones;
            bone = address.ptr + 1;
            wyvern_bone_lengths[i] = sqrtf(bone->local_pos[0] * bone->local_pos[0] +
                                           bone->local_pos[1] * bone->local_pos[1] +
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
    ctrl->on_update = Wyvern_Update;
    ctrl->on_hit_b = enemy_wyvern_update_death;
    ctrl->on_damage = enemy_w46_d_wyvern_takeoff_step;
    ctrl->on_weapon_hit = Wyvern_CheckWeaponRecoil;
    ctrl->on_check_guard = enemy_wyvern_on_hit;
    ctrl->on_alert = enemy_wyvern_on_collide;
    ctrl->sight_range = 9.99998e11f;
    ctrl->actor->bones[23].skip_anim = 1;
    ctrl->actor->bones[24].skip_anim = 1;
    entity_w31_d_queue_step_handler(ctrl, enemy_w37_j_wyvern_sweep_step);
}
