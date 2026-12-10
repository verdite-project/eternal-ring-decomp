/* Enemy orb link and caster combat AI handlers (0x001533F0 - 0x00154A6B). */
#ifndef ER_ENEMY_ENEMY_W48_F_H
#define ER_ENEMY_ENEMY_W48_F_H

#include "common.h"
#include "actor.h"

typedef void (*EnemyW48FStepFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern s32 entity_act_c_blend_channels(ActorCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer,
        s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern void entity_ai_reset_sub_timers(ActorCtrl *ctrl);
extern void entity_caster_attack_a(ActorCtrl *ctrl, ModelInstance *actor);
extern void entity_caster_ensure_summon(ActorCtrl *ctrl);
extern void entity_caster_idle(ActorCtrl *ctrl);
extern f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 speed, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 turn_rate);
extern void *entity_w41_b_set_band_step_handler(ActorCtrl *ctrl, EnemyW48FStepFn fn0,
        EnemyW48FStepFn fn1, EnemyW48FStepFn fn2, EnemyW48FStepFn fn3, EnemyW48FStepFn fn4);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
extern void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);

extern f32 D_0035C078;
extern f32 D_0035C07C;
extern f32 D_0035C080;
extern f32 D_0035C084;
extern f32 D_0035C088;
extern f32 D_0035C08C;
extern f32 D_0035C090;
extern f32 D_0035C094;
extern f32 D_0035C098;
extern f32 D_0035C09C;
extern f32 D_0035C0A0;
extern f32 D_0035C0A4;
extern f32 D_0035C0C4;
extern f32 D_0035C0C8;

s32 enemy_w48_f_set_linked_progress(ActorCtrl *ctrl, f32 value);
void enemy_w48_f_caster_decide(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w48_f_caster_attack_b(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w48_f_caster_spell(ActorCtrl *ctrl, ModelInstance *actor);
s32 enemy_w48_f_caster_move(ActorCtrl *ctrl, ModelInstance *actor, s32 play_intro);
#endif
