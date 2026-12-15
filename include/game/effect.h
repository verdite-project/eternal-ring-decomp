#ifndef ER_GAME_EFFECT_H
#define ER_GAME_EFFECT_H

#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/libdev.h"

/* One of the six orbs of the orb-slot effect (kind 48): its position and the magic it stands for
   (index into magic_info_table; 0: no orb). Orbs 0-2 gather on the left, 3-5 on the right. */
typedef struct EffectOrbSlot {
    f32 pos[4];
    f32 unk_10[4];
    f32 scale[4];
    s32 unk_30;
    u8 magic_id;
    u8 pad_35[0x4B];
} EffectOrbSlot;

extern EffectOrbSlot forge_orb_storage[];
/* the six orb slots in use, each pointing into forge_orb_storage */
extern EffectOrbSlot *forge_orb_slots[6];
extern s32 D_003306F8[4][4];
extern SpellStateFunc spell_update_handlers[];
extern f32 D_0034BFD0[4];
extern f32 D_0034C310[4];
extern ActorCtrl *spell_target_actors[];
extern s32 spell_target_count;

/* Four particle kinds or palette indices, copied whole into a local. */
typedef struct {
    s32 v[4];
} EffectIntQuad;

extern const EffectIntQuad track_spark_kinds;
extern const EffectIntQuad D_00355D60;
extern const EffectIntQuad D_00355D70;
extern const Vec4 D_00354DA0;
extern const Vec4 D_00354DB0;
extern const Vec4 D_00354DD0;
extern const Vec4 D_00355C30;
extern const Vec4 D_00355C60;
extern const Vec4 D_00355C70;
extern const Vec4 D_00355C80;
extern const Vec4 lob_impact_color;
extern const Vec4 D_00355CC0;
extern const Vec4 D_00355CF0;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_32_vec4;
extern const Vec4 D_00355BF0;
extern const Vec4 D_00355CF0;
extern const Vec4 D_00355D00;
extern const Vec4 D_00355D10;
extern const Vec4 D_00355D30;
extern const Vec4 D_00355D50;
extern const Vec4 D_00355D80;
extern const Vec4 D_00355D90;
extern const Vec4 D_00355DA0;
extern const Vec4 D_00355DD0;
extern const Vec4 D_00355DE0;
extern const Vec4 D_00355E00;
extern const Vec4 D_00355E10;
extern const Vec4 D_00355E20;
extern const Vec4 D_00355E30;
extern const Vec4 D_00355E50;
extern const Vec4 D_00355E80;
extern const Vec4 D_00355EA0;
extern const Vec4 D_00355EB0;
extern const Vec4 D_00355F40;
extern const Vec4 D_00355F50;
extern const Vec4 D_00355EC0;
extern const Vec4 D_00355F00;
extern const Vec4 D_00355F90;
extern const Vec4 D_00355FA0;
extern const Vec4 D_00356020;
extern const Vec4 D_00356030;
extern const Vec4 D_00356040;
extern const Vec4 D_00356050;
extern const Vec4 D_00356060;
extern const Vec4 D_00356090;
extern const Vec4 D_003560A0;
extern const Vec4 D_003560B0;
extern const Vec4 D_003560C0;
extern const Vec4 D_003560D0;
extern const Vec4 D_003560E0;
extern const Vec4 D_00356120;
extern const Vec4 D_00356130;
extern const Vec4 D_00356160;
extern const Vec4 D_00356170;
extern const Vec4 D_003561A0;
extern const Vec4 D_003561B0;
extern const Vec4 player_spell_scale_vec4;
extern f32 effect_last_spawn_pos[];
extern f32 effect_camera_spawn_pos[4];
extern f32 D_001F5380[];
/* [0] is the step most travelling spells run each frame before their own (move, hit checks);
   the steps return how the move ended */
extern SpellMoveFn effect_spell_state_funcs[];
extern SpellHitTestFn spell_actor_hit_tests[];

s32 effect_behav_rand_slot(void);
s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
void Particle_GatherOrbGroups(Particle *particle);
void Particle_MergeOrbGroups(Particle *particle);
void ForgeOrb_SpawnLink(f32 *from, f32 *to);
void effect_behav_set_neck_visible(ModelInstance *actor, s32 visible);
void effect_behav_aim_wing_bones(ModelInstance *actor, f32 tilt);
void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
void effect_emit_a_noop(s32 pos_x, s32 pos_y, s32 side);
void effect_emit_a_close_menu(s32 menu_id);
void effect_emit_e_orb_noop_a(void);
void effect_emit_e_orb_noop_b(void);
void effect_fx_noop_a(void);
void effect_fx_noop_b(void);
void effect_fx_noop_c(void);
void effect_fx_noop_d(void);
s32 effect_get_burst_count(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
s32 effect_is_within_arena(f32 *pos);
void effect_w28_e_draw_item_icon(s32 icon_id, s32 pos_x, s32 pos_y, s32 shade, s32 alpha, s32 mode);
void effect_w29_b_set_active_actor_marks(s32 value);
void effect_w33_c_copy_camera_ground_pos(void);
void effect_w35_c_beam_noop_a(void);
void effect_w35_c_beam_noop_b(void);
s32 effect_w45_a_is_special_spell(s32 spell_id);
s32 Effect_TurnToward(f32 *pos, f32 *rot, f32 *target, f32 max_angle);
void Effect_AimAngles(f32 *from, f32 *to, f32 *out_pitch, f32 *out_yaw);
void effect_w33_c_spawn_camera_flash(f32 *color, f32 alpha);
void effect_behav_emerge_step(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_raise_head(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_hover_cycle(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_dive_finish(ActorCtrl *ctrl, ModelInstance *actor);
void func_0012A1A0(s32 power, f32 *pos, f32 *target);
void func_00127E28(EffectOrbSlot *orb, s32 index);
void func_00128478(EffectOrbSlot *orb, s32 index);
void effect_behav_primary_update(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_retract_step(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_init_slot(ActorCtrl *ctrl, ModelInstance *actor, s32 slot_idx);
void effect_behav_copy_spawn_pos(f32 *out_pos, ActorCtrl *ctrl, s32 slot_idx);
void effect_behav_aim_neck_bones(ActorCtrl *ctrl, ModelInstance *actor);
f32 effect_behav_calc_flap_wave(ActorCtrl *ctrl);
void effect_orb_enter(ActorCtrl *ctrl);
void effect_orb_idle_wait(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_update(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_on_hit(ActorCtrl *ctrl);
void effect_orb_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_steer_hover(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_choose_mode(ActorCtrl *ctrl);
void effect_orb_set_linked_param(ActorCtrl *ctrl, f32 value);
void effect_orb_update_child_rings(ActorCtrl *ctrl);
void effect_burst_trigger(ActorCtrl *ctrl, void *target);
s32 effect_burst_run(ActorCtrl *ctrl, void *target);
s32 effect_burst_step(ActorCtrl *ctrl, void *target, s32 anim_id);
s32 effect_push_step_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_sfx_motion_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_motion_mask_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
s32 effect_sfx_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
void effect_free_voice_cb(ActorCtrl *ctrl);
void effect_set_origin(ActorCtrl *ctrl, f32 *vec);
s32 Beam_StartAttackOnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage);
s32 effect_beam_on_trigger_b(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info);
void effect_beam_recover(ActorCtrl *ctrl);
void effect_beam_start_attack(ActorCtrl *ctrl);
void effect_beam_set_mode(ActorCtrl *ctrl, s32 mode);
void effect_beam_play_voice(ActorCtrl *ctrl, s32 index, s32 param_a);
void effect_guardian_spawn(ActorCtrl *ctrl);
void effect_w29_b_max_actor_mark(ActorCtrl *actor_slot, s32 value);
void effect_w29_b_max_actor_rank(ActorCtrl *actor_slot, s32 value);
f32 effect_w29_b_get_actor_resist(ActorCtrl *actor_slot, s32 index);
void effect_w29_b_init_actor_target(
        ActorAttack *attack, DamageTarget *target, ActorCtrl *actor_slot);
void effect_w29_b_init_player_target(ActorAttack *attack, DamageTarget *target);
Spell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, ActorAttack *attack, u32 flags);
void effect_emit_b_ring_init(Spell *spell);
void effect_emit_b_ring_update(Spell *spell);
void effect_emit_b_trail_init(Spell *spell);
void effect_emit_b_trail_update(Spell *spell);
void effect_emit_b_orb_init(Spell *spell);
void effect_emit_b_orb_update(Spell *spell);
void effect_emit_b_ground_init(Spell *spell);
void effect_emit_d_spell_a_init(Spell *spell);
void effect_emit_d_spell_b_init(Spell *spell);
void effect_emit_d_spell_c_init(Spell *spell);
void effect_emit_d_burst_init(Spell *spell);
void effect_emit_d_beam_init(Spell *spell);
void effect_emit_d_beam_update(Spell *spell);
void effect_emit_d_arc_init(Spell *spell);
void effect_emit_d_delay_init(Spell *spell);
void effect_emit_e_orb_cleanup_a(Spell *spell);
void effect_emit_e_orb_cleanup_b(Spell *spell);
void effect_emit_e_blast_init(Spell *spell);
void effect_emit_e_beam_init(Spell *spell);
void effect_emit_e_target_orb_init(Spell *spell);
void effect_emit_e_target_orb_update(Spell *spell);
void effect_emit_f_orb_a_update(Spell *spell);
void effect_emit_f_orb_a_fly(Spell *spell);
void effect_emit_f_orb_a_burst(Spell *spell);
void BeamEffect_Init(Spell *spell);
void BeamEffect_Update(Spell *spell);
void effect_emit_f_orb_c_init(Spell *spell);
void effect_emit_f_orb_c_update(Spell *spell);
void effect_emit_f_orb_d_init(Spell *spell);
void effect_emit_f_orb_d_update(Spell *spell);
void effect_emit_f_orb_d_setup(Spell *spell);
s32 effect_w29_b_copy_target_pos(Spell *spell);
s32 effect_w29_b_copy_target_xz(Spell *spell);
s32 effect_w29_b_get_target_bounds(Spell *spell, f32 *out_radius, f32 *out_half_height, f32 scale);
void effect_w29_b_set_spell_faction(Spell *spell, s32 faction);
Spell *Spell_AllocSlot(s32 *out_slot_id);
void effect_w29_b_dispatch_init(Spell *spell);
void Spell_UpdateAll(void);
void effect_w29_b_spell_0_init(Spell *spell);
void effect_w29_b_spell_0_update(Spell *spell);
void effect_w31_h_spark_emitter_init(Spell *spell);
void effect_w31_h_beam_emitter_init(Spell *spell);
void effect_w31_h_beam_emitter_update(Spell *spell);
void effect_w31_h_clear_active_flag(Spell *spell);
void effect_w31_h_noop(Spell *spell);
void SpiralSpell_Init(Spell *spell);
void SpiralSpell_Update(Spell *spell);
void effect_w32_c_bolt_spell_init(Spell *spell);
void effect_w32_c_bolt_spell_update(Spell *spell);
void effect_w32_c_lightning_clear(Spell *spell);
void effect_w32_c_lightning_update(Spell *spell);
void effect_w33_b_spell_5_init(Spell *spell);
void effect_w33_b_spell_6_init(Spell *spell);
void effect_w33_b_spell_7_init(Spell *spell);
void SparkEmitter_Update(Spell *spell);
void LightningSpell_Aim(Spell *spell);
void TrailEmitter_Update(Spell *spell);
void BurstEmitter_Update(Spell *spell);
void LightningSpell_Strike(Spell *spell);
void effect_w33_c_find_spell_target(Spell *spell);
s32 effect_w33_c_is_actor_hit(Spell *spell, ActorCtrl *actor_slot);
void effect_w33_c_mark_actor_hit(Spell *spell, ActorCtrl *actor_slot);
u64 effect_w33_c_is_player_hit(Spell *spell);
void effect_w33_c_mark_player_hit(Spell *spell);
s32 effect_w33_c_follow_target_center(Spell *spell);
void effect_w34_d_spell_b_init(Spell *spell);
void effect_w34_d_spell_b_update(Spell *spell);
void effect_w34_e_ring_burst_emit(Spell *spell);
void effect_w34_e_spell_end(Spell *spell);
void effect_w35_a_spell_init(Spell *spell);
void effect_w35_c_beam_init(Spell *spell);
void effect_w35_f_burst_spell_init(Spell *spell);
void effect_w36_c_spell_update(Spell *spell);
void effect_w38_i_spell_init(Spell *spell);
void effect_w40_j_spell_init(Spell *spell);
void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 distance);
void effect_w45_a_place_behind_camera(Spell *spell, f32 distance);
void effect_w45_a_reset_spell_ground(Spell *spell);
void effect_w45_a_drop_spell_a(Spell *spell);
void effect_w45_a_drop_spell_b(Spell *spell);
void effect_w45_a_drop_spell_c(Spell *spell);
s32 effect_w46_e_check_actor_hit_a(Spell *spell, ActorCtrl *actor_slot);
s32 effect_w46_e_check_actor_hit_b(Spell *spell, ActorCtrl *actor_slot);
void effect_w46_e_bind_spell_target(Spell *spell);
void effect_w49_g_pillar_init(Spell *spell);
void Particle_StepTowardGoal(Particle *particle);
void Particle_InitMotion(Particle *particle);
void Particle_UpdateMotion(Particle *particle);
void Particle_InitMotionKeepColor(Particle *particle);
void func_00159600(Particle *particle);
void func_001597D0(Particle *particle);
void Particle_InitColorFade(Particle *particle);
void Particle_UpdateArch(Particle *particle);
void Particle_InitChain(Particle *particle);
void Particle_UpdateChain(Particle *particle);
void Particle_PickChainTurn(Particle *particle, f32 *angles);
void Particle_InitDrop(Particle *particle);
void Particle_UpdateDrop(Particle *particle);
void Particle_UpdateFlyDir(Particle *particle);
void Particle_InitFlyFade(Particle *particle);
void Particle_UpdateFlyFade(Particle *particle);
void Particle_CycleModelParts(Particle *particle);
void Particle_UpdateSwell(Particle *particle);
void effect_fx_snap_behind_player(Particle *particle);
void Particle_InitSpinGrow(Particle *particle);
void Particle_UpdateGrowRoll(Particle *particle);
void Particle_InitPartCycleFlipPitch(Particle *particle);
void Particle_InitGrowTumble(Particle *particle);
void Particle_UpdateGrowTumble(Particle *particle);
void Particle_InitFlyGrow(Particle *particle);
void Particle_UpdateFlyGrow(Particle *particle);
void Particle_InitFlyGrowFlipPitch(Particle *particle);
void Particle_InitRingBurst(Particle *particle);
void Particle_UpdateRingBurst(Particle *particle);
void Particle_InitScatter(Particle *particle);
void Particle_UpdateBounceFade(Particle *particle);
void Particle_InitBounce(Particle *particle);
void Particle_UpdateBounce(Particle *particle);
void Particle_UpdateGrowRise(Particle *particle);
void enemy_act_a_orient_from_vel(Particle *particle);
void Particle_StepColorFade(Particle *particle);
void Particle_InitArc(Particle *particle);
void Particle_UpdateArc(Particle *particle);
void Particle_UpdateArcBolt(Particle *particle);
void func_001608F0(Particle *particle);
void Particle_CircleCamera(Particle *particle);
void Particle_UpdateJitterFall(Particle *particle);
void Particle_InitScalePulse(Particle *particle);
void Particle_UpdateScalePulse(Particle *particle);
void Particle_UpdateSink(Particle *particle);
void Particle_InitGlide(Particle *particle);
void Particle_UpdateGlide(Particle *particle);
void Particle_UpdateDriftFade(Particle *particle);
void Particle_UpdateBeamDrift(Particle *particle);
void Particle_UpdateSpiralRise(Particle *particle);
void Particle_InitVortex(Particle *particle);
void Particle_RaiseVortex(Particle *particle);
void Particle_LiftVortex(Particle *particle);
void Particle_BurstVortex(Particle *particle);
void Particle_InitCenteredGlow(Particle *particle);
void Particle_UpdateCenteredGlow(Particle *particle);
void Particle_UpdateGlowRise(Particle *particle);
void Particle_InitMoveInOut(Particle *particle);
void Particle_UpdateMoveInOut(Particle *particle);
void Particle_InitBolt(Particle *particle);
void Particle_UpdateBolt(Particle *particle);
s32 Particle_SteerBoltToTarget(Particle *particle, f32 *target_pos, f32 *rot);
void Particle_PickBoltBranchTarget(Particle *particle, ParticleExtra *extra);
void func_0015D388(Particle *particle);
void Particle_InitToss(Particle *particle);
void Particle_UpdateToss(Particle *particle);
void particle_dispatch_init(Particle *particle);
void particle_init_flash(Particle *particle);
void particle_init_orbit(Particle *particle);
void particle_update_reset_color(Particle *particle);
void Particle_InitOrientedToss(Particle *particle);
void Particle_UpdateFadingToss(Particle *particle);
void Particle_OrientToVelocity(Particle *particle);
void Particle_FadeColorInOut(Particle *particle);
void Particle_InitFlyDrop(Particle *particle);
void Particle_UpdateFlyDrop(Particle *particle);
void Particle_InitArcBolt(Particle *particle);
void Particle_FlyDropMove(Particle *particle);
void Particle_FlyDropFall(Particle *particle);
void effect_fx_arc_update(Particle *particle);
void enemy_w39_a_step_scatter(Particle *particle);
void Particle_UpdateFloatEmber(Particle *particle);
void Model_NumberParts(ModelInstance *model);
void Particle_ScatterBurst(Particle *particle);
void Particle_ScatterFall(Particle *particle);
s32 Particle_SteerArcBolt(Particle *particle, f32 *target_pos, f32 *rot);
s32 effect_orb_check_child_hit(ActorCtrl *ctrl, Spell *hit, SpellHitInfo *hit_info);

/* The spiral emitter may clear the mode later while retaining the delay. */
static inline void Particle_SetSpiralScaleInline(u8 mode, s32 scale_delay) {
    PARTICLE_CTRL_BITS(&effect_particle_params)->top |= mode;
    effect_particle_params.unk_0C = scale_delay;
}

static inline void Particle_SetSpawnControlInline(u8 top_flags) {
    effect_particle_params.ctrl = 0;
    /* Applying the flag mask by byte preserves the ordering of the spawn parameters. */
    PARTICLE_CTRL_BITS(&effect_particle_params)->top |= top_flags;
}

static inline void Model_NumberPartsInline(ModelInstance *model) {
    s32 zeros;
    s32 i;

    zeros = 0;
    for (i = 0; i < model->part_count; i++) {
        Bone *bone = &model->bones[i];
        /* The first zero test uses the byte directly, before the range checks. */
        const u8 *state = &bone->hidden;

        if (*state != 0 && bone->hidden >= model->part_count) {
            return;
        }

        if (bone->hidden == 0 || bone->hidden >= model->part_count) {
            if (zeros >= 2) {
                break;
            }

            zeros++;
        }
    }

    if (zeros < 2) {
        return;
    }

    for (i = 0; i < model->part_count; i++) {
        model->bones[i].hidden = i;
    }
}
#endif
