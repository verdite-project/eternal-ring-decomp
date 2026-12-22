#ifndef ER_ACTOR_H
#define ER_ACTOR_H

#include "common.h"
#include "particle.h"
#include "sdk/libvu0.h"

enum {
    PATROL_BOSS_ADVANCE = 0,
    PATROL_BOSS_WAIT = 1,
    PATROL_BOSS_CHARGE = 2
};

/* One colour or light matrix row as Light_SetBrightnessMode and the stage load copy it: only
   4-byte aligned, so a row copy moves it with unaligned double-word loads and stores. */
typedef struct {
    f32 v[4];
} ColorRow;

/* One node of a model's hierarchy. A model is an array of them; a model pointer points at
   its first bone. */
typedef struct Bone {
    f32 mat[4][4];
    f32 local_pos[4];
    f32 rot[4];
    f32 scale[4];
    struct Bone *child;
    struct Bone *sibling;
    u8 hidden;
    u8 environment_mapped; /* adds a reflection pass on models with the environment flag */
    u16 unk_7A;
    s32 keyframe_idx;
    u8 pad_80[4];
    void *verts;
    u8 skip_anim;
    u8 anim_id;
    u8 channel_mask;
    u8 pad_8B;
    u16 frame_timer;
    u8 pad_8E[0x12];
} Bone;

typedef struct ActorInfo ActorInfo;
typedef struct ActorData ActorData;
typedef struct ActorCtrl ActorCtrl;
typedef struct AnimBank AnimBank;

struct Spell;
struct SpellHitInfo;

/* One mesh of a model's OMD data (ModelInstance.omd_slots): its draw packet holds strip_count
   triangle strips. */
typedef struct ModelOmdSlot {
    u32 offset;
    u8 pad_04[6];
    u16 strip_count;
    u8 pad_0C[4];
} ModelOmdSlot;

/* One mesh link of an OP2 model (ModelInstance.op2_extra, render flag 0x4000): the part id it
   follows, replaced by the unk_06 of the animation track with that part id when a clip binds. */
typedef struct ModelOp2Link {
    s32 vert_count;
    s32 norm_count;
    s32 part_id;
    s32 resolved;
} ModelOp2Link;

typedef struct {
    f32 unk_00;
    f32 height_limit;
    f32 unk_08;
    f32 clip_dist;
} ActorLimits;

/* One instance of a model in the world: an actor's body, a prop or a piece of the stage.
   entity_model_slots and the stage's model, prop and actor slot arrays hold them. */
typedef struct ModelInstance {
    u16 model_id;
    u16 flags;
    u16 part_count;
    u16 mesh_count;
    struct ModelPartDef *part_defs;
    ActorCtrl *ctrl;
    sceVu0FMATRIX view_mat;
    sceVu0FMATRIX world_mat;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 color[4];
    f32 packet_vector[4];
    Bone *bones;
    AnimBank *anim_bank;
    u16 render_flags;
    u16 flags2;
    u8 *omd_packet_end;
    ModelOmdSlot *omd_slots;
    ModelOp2Link *op2_extra;
    struct ModelHmdHeader *hmd_data;
    ActorInfo *info;
    u32 vmd_count;
    void *vmd_data;
    u8 pad_108[8];
    f32 range_sq;
    f32 radius;
    f32 height;
    ActorData *data;
    ActorLimits limits;
    f32 engage_range;
    u8 *alt_packet_end;
    struct ModelInstance *linked_model;
    ModelOmdSlot *sub_omd_slots;
    void *point_light;
    u8 pad_144[2];
    u8 loop_mask;
    u8 anim_flags;
    u8 channel_anims[8];
    s16 death_frames; /* counts up to 0x80 while a defeated actor fades out */
    s16 flash_timer;
    u8 *sub_packet_end;
    u16 model_index;
    u8 unk_15A;
    u8 tex_bank_shifted;
    f32 tune_scale;
    u8 pad_160[0x20];
} ModelInstance;

/* The spawn record of a stage actor (ModelInstance.info). */
struct ActorInfo {
    f32 pos[4];
    f32 rot[4];
    f32 base_scale[4];
    s32 item_id; /* an item model's id: items below 200, rings to 300, spell rings to 500, then magic */
    u16 stage_layer;
    u8 spawn_mode;
    u8 pad_37;
    union {
        struct {
            u16 default_flags2;
            u8 pad_02[2];
            u8 area; /* the stage area the model belongs to (StageControl.area_visible) */
            u8 unk_05;
            u16 script_id;
        } fields;
        u32 word;
        u64 bits;
    } flags;
    f32 base_radius;
    f32 base_height;
    s32 data_index;
    f32 far_threshold; /* replaces the controller's last target range threshold when set */
    ActorLimits limits;
    s16 color[4];
    u8 packet_vector[4];
    u16 interaction_script_id;
    u8 parent_index;
    u8 placement_index;
    s16 init_param;
    s16 drop_model_id;
    s16 alt_drop_model_id;
    u8 drop_chance;
    u8 alt_drop_chance;
    u8 pad_78[8];
};

/* An effect attached to a bone of a model. */
typedef struct {
    u8 pad_00[0x10];
    s32 remove_flag;
    u8 pad_14[0x38];
    f32 unk_4C;
    f32 pos[4];
    u8 pad_60[4];
    f32 unk_64;
} BoneFxHandle;

/* One key of an AnimTrack (0x80 bytes): the frame it starts at, the frames to the next key,
   and the bone position, rotation and scale with the Hermite tangents of the first two. */
typedef struct AnimKeyframe {
    u16 frame_time;
    u16 duration;
    u8 pad_04[0xC];
    f32 pos[4];
    f32 pos_in_tan[4];
    f32 pos_out_tan[4];
    f32 rot[4];
    f32 rot_in_tan[4];
    f32 rot_out_tan[4];
    f32 scale[4];
} AnimKeyframe;

/* The header of one animation clip of an AnimBank. */
typedef struct {
    u8 pad_00[8];
    u16 part_count;
    u8 pad_0A[2];
    u32 duration;
} AnimClip;

/* The keyframes of one bone in an animation. The child and sibling links are offsets of other
   tracks from the clip start (zero for none). */
typedef struct {
    u16 keyframe_count;
    u8 pad_02[2];
    u16 part_index;
    u16 unk_06;
    u8 pad_08[0x28];
    AnimKeyframe *keyframes;
    u8 pad_34[4];
    u32 child_offset;
    u32 sibling_offset;
} AnimTrack;

/* A model's loaded animations (ModelInstance.anim_bank). */
struct AnimBank {
    AnimClip *clips[32];
    AnimTrack *tracks[32];
    u8 clip_count;
    u8 active_slot;
    u16 frame_timer;
    u8 pad_104[0xC];
};

/* The range test an actor applies to its target (Actor_CalcTargetBand): height, angle and four
   distance thresholds. */
typedef struct ActorTargetRange {
    f32 max_y;
    f32 max_angle;
    f32 thresholds[4];
} ActorTargetRange;

/* A controller's step handler (ActorCtrl.step_fn). Unprototyped: entity_set_step_handler calls it
   with the controller and its model instance, entity_w43_j_run_step_and_check_changed with the
   controller only, and handlers take one or both. Neither reads a result, so handlers are void;
   a few return their last call's value (retail keeps the call and the epilogue after it, where a
   void function jumps to its last callee) and are passed through ACTOR_VALUE_STEP. */
typedef void (*ActorStepFn)();

#define ACTOR_VALUE_STEP(fn) ((ActorStepFn)(void (*)(void))(fn))

/* A controller's per-frame callback (ActorCtrl.on_update, unk_F8): called with the controller and
   its model instance; most take the controller only. */
typedef void (*ActorEventFn)(ActorCtrl *ctrl, ModelInstance *actor);
/* A controller callback that takes only the controller (on_in_range, unk_E0). */
typedef void (*ActorCallbackFn)(ActorCtrl *ctrl);

typedef struct ActorWorkCombat {
    u8 pad_00[0xF];
    s8 track_target;
    s32 action_timer;
    s32 burst_shots;
    u8 pad_18[0x14];
    s32 cooldown;
    u8 pad_30[0x10];
    void *on_attack;
    void *on_defend;
    f32 vel_x;
    f32 vel_z;
    u8 pad_50[0x8];
} ActorWorkCombat;

/* The patrol boss switches movement mode independently of the current AI step. */
typedef struct ActorWorkPatrolBoss {
    u8 pad_00[0x8];
    s8 strike_hit;
    u8 pad_09[3];
    s8 attack_active;
    s8 move_mode;
    u8 pad_0E;
    s8 requested_mode;
    s32 action_timer;
    s32 out_of_range_frames;
    u8 pad_18[8];
    s32 turn_frames;
    u8 pad_24[4];
    s32 move_phase;
    s32 move_timer;
    u8 pad_30[0x18];
    f32 start_yaw;
    f32 turn_delta;
    u8 pad_50[4];
} ActorWorkPatrolBoss;

typedef struct ActorWorkAim {
    u8 pad_00[0x8];
    s8 hit_flag;
    s8 hit_flag_b;
    u8 pad_0A[0x2];
    s8 attack_active;
    s8 active_flag;
    s8 phase;
    s8 track_target;
    s32 action_timer;
    s32 sub_timer;
    s32 strafe_count;
    s32 orbit_frames;
    s32 wing_angle_a;
    s32 action_timer_24;
    s32 phase_timer;
    s32 move_timer;
    f32 aim_pos[3];
    f32 aim_z_offset;
    f32 goal_pos[3];
    f32 move_speed;
    f32 height_offset;
    f32 max_height;
} ActorWorkAim;

typedef struct ActorWorkCallbacks {
    u8 pad_00[0x8];
    s8 state_a;
    s8 state_b;
    s8 move_state;
    u8 pad_0B[0x9];
    s32 unk_14;
    u8 pad_18[0xC];
    s32 move_timer;
    s32 timer_b;
    s32 timer_a;
    s32 timer_c;
    u8 pad_34[0x4];
    void *cb_a;
    void *cb_b;
    void *cb_c;
    f32 pitch_speed;
    f32 yaw_speed;
    f32 move_speed;
    u8 pad_50[0x8];
} ActorWorkCallbacks;

typedef struct ActorWorkHover {
    u8 pad_00[0x8];
    s8 hit_flag_a;
    s8 hit_flag_b;
    u8 pad_0A[0x3];
    s8 wing_mode;
    u8 pad_0E[0x1];
    u8 track_target;
    s32 action_param;
    u8 pad_14[0x18];
    s32 cast_cooldown;
    f32 start_yaw;
    u8 pad_34[0xC];
    s32 sub_mode;
    u8 pad_44[0x4];
    s32 aim_yaw;
    s32 aim_pitch;
    u8 pad_50[0x30];
    f32 hover_height;
    s32 wing_phase;
    f32 hover_speed;
    u8 pad_8C[0x4];
} ActorWorkHover;

typedef struct ActorWorkWalk {
    u8 pad_00[0x8];
    s8 hit_flag;
    u8 pad_09[0x2];
    s8 active_flag;
    s8 stance_flag;
    s8 aim_head_flag;
    s8 aim_sub_flag;
    s8 track_target;
    u8 pad_10[0xC];
    s32 walk_state;
    s32 walk_timer;
    s32 sub_cooldown;
    s32 sub_state;
    s32 sub_timer;
    u8 pad_30[0x10];
    s32 turn_count;
    s32 aggro_flag;
    f32 target_yaw;
    void *sub_handler;
    u8 pad_50[0x8];
} ActorWorkWalk;

typedef struct ActorWorkLinked {
    u8 pad_00[0x8];
    s8 anim_sub;
    s8 anim_sub_b;
    u8 pad_0A[0x2];
    s8 hit_flag;
    u8 pad_0D[0x1];
    s8 phase;
    s8 track_target;
    s32 slot_counts[7];
    union {
        ActorEventFn action;
        f32 *target_pos;
        struct Spell *spell;
        BoneFxHandle *effect;
    } link;
    f32 turn_start_yaw;
    f32 turn_yaw_diff;
    u8 pad_38[0x8];
    s32 turn_count;
    f32 offset_x;
    f32 offset_y;
    void *linked_ctrl;
    u8 pad_50[0x8];
} ActorWorkLinked;

/* The wyvern flying to a goal and landing there: whether its landing hit has been applied,
   whether the wing-fold blend has finished, a frame counter for that blend and the goal position
   (x and z, then y). */
typedef struct ActorWorkWyvernLand {
    u8 pad_00[0x8];
    s8 hit_done;
    s8 wings_folded;
    u8 pad_0A[0x5];
    s8 track_target;
    s32 fold_timer;
    u8 pad_14[0x1C];
    f32 goal_x;
    f32 goal_z;
    u8 pad_38[0x1C];
    f32 goal_y;
} ActorWorkWyvernLand;

typedef struct ActorWorkAnchor {
    u8 pad_00[0x8];
    s8 hit_flag;
    u8 pad_09[0x5];
    s8 aim_active;
    s8 sub_phase;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 countdown;
    u8 pad_20[0x4];
    s32 action_timer;
    s32 dash_count;
    void *anchor_pos;
    f32 prev_dist;
    f32 target_delta;
    u8 pad_38[0x4];
    f32 aim_pos[3];
    f32 turn_rate;
    f32 move_speed;
    u8 pad_50[0x8];
} ActorWorkAnchor;

typedef struct ActorWorkSpawn {
    u8 pad_00[0xB];
    s8 active_flag;
    s8 stance_flag;
    s8 aim_head_flag;
    s8 phase;
    s8 track_target;
    s32 action_timer;
    s32 patrol_timer;
    u8 pad_18[0x10];
    s32 dash_count;
    s32 spawn_slot;
    u8 pad_30[0x14];
    s32 aggro_flag;
    f32 offset_x;
    f32 offset_y;
    u8 pad_50[0x8];
} ActorWorkSpawn;

/* The height of the spawn position, set for every actor when its controller is set up. */
typedef struct ActorWorkSpawnY {
    u8 pad_00[0x50];
    f32 spawn_y;
} ActorWorkSpawnY;

/* The wing-flapping flyer of entity_act_f_init_wings: a hit flag per flight, the flights aimed at
   the target, the frames to rest between flights, the flight frame count, two wing flap angles
   with their directions, and the flight yaw, start position and travel. */
typedef struct ActorWorkWingFlight {
    u8 pad_00[0x8];
    s8 hit_flag;
    u8 pad_09[0x7];
    s32 dives;
    s32 unk_14;
    s32 rest_timer;
    s32 flight_frames;
    s32 wing_angle_a;
    s32 wing_dir_a;
    s32 wing_angle_b;
    s32 wing_dir_b;
    f32 flight_yaw;
    f32 start_pos[3];
    f32 flight_delta[3];
} ActorWorkWingFlight;

/* The orb's work area: the bone effect it keeps linked and its drift offsets. */
typedef struct ActorWorkLinkedFx {
    u8 pad_00[0x2C];
    BoneFxHandle *linked;
    u8 pad_30[0x18];
    f32 offset_x;
    f32 offset_y;
    u8 pad_50[0x8];
} ActorWorkLinkedFx;

typedef struct ActorWorkAction {
    u8 pad_00[0xE];
    s8 aim_enabled;
    s8 track_target;
    s32 action_param;
    u8 pad_14[0x10];
    s32 action_timer;
    s32 phase_timer;
    void *action_fn;
    s32 sub_counter;
    u8 pad_34[0xC];
    s32 sub_mode;
    void *wing_action_fn;
    s32 aim_yaw;
    f32 wing_tilt;
    u8 pad_50[0x8];
} ActorWorkAction;

typedef struct ActorWorkBeam {
    u8 pad_00[0x8];
    s8 hit_flag;
    u8 pad_09[0x5];
    s8 turn_side;
    s8 sub_phase;
    s32 turn_frames;
    s32 idle_frames;
    s32 hop_anim;
    u8 pad_1C[0xC];
    s32 dash_count;
    s32 unk_2C;
    f32 start_yaw;
    f32 turn_delta;
    u8 pad_38[0x10];
    union {
        struct ModelBehavBeam *beam;
        s32 raw;
    } work48;
    f32 target_yaw;
    u8 pad_50[0x8];
} ActorWorkBeam;

typedef struct ActorWorkStalker {
    u8 pad_00[0x8];
    s8 hit_flag;
    u8 pad_09[0x3F];
    f32 move_speed;
    s32 unk_4C;
    u8 pad_50[0x8];
} ActorWorkStalker;

typedef struct ActorWorkDodge {
    u8 pad_00[0x30];
    f32 start_pos[3];
    u8 pad_3C[0x1C];
} ActorWorkDodge;

typedef struct ActorWorkEffect {
    u8 pad_00[0x14];
    struct Spell *effect;
    u8 pad_18[0x28];
    f32 goal_pos[3];
    f32 breath_scale;
    u8 pad_50[0x8];
} ActorWorkEffect;

typedef struct ActorWorkOrb {
    u8 pad_00[0x8];
    s8 hit_flag;
    u8 pad_09[0x5];
    s8 turn_side;
    s8 sub_phase;
    s32 shots_left;
    u8 pad_14[0x1C];
    f32 aim_yaw;
    u8 pad_34[0x14];
    void *orb_fx;
    f32 *orb_pos;
    u8 pad_50[0x8];
} ActorWorkOrb;

typedef struct ActorWorkBoneFx {
    u8 pad_00[0x24];
    BoneFxHandle *primary_fx[3];
    u8 pad_30[0x18];
    BoneFxHandle *aux_fx[2];
    u8 pad_50[0x8];
} ActorWorkBoneFx;

typedef struct ActorWorkDebugMenu {
    u8 pad_00[0x24];
    s32 cursor;
    u8 pad_28[0x30];
} ActorWorkDebugMenu;

typedef struct ActorWorkDebugPlace {
    u8 pad_00[0x30];
    f32 offset[3];
    f32 yaw_offset;
    u8 pad_40[0x18];
} ActorWorkDebugPlace;

/* The debug animation viewer: play state, the clip and frame shown, and the camera it holds. */
typedef struct ActorWorkDebugAnim {
    u8 pad_00[0x8];
    s8 playing;
    s8 reverse;
    s8 camera_held;
    u8 pad_0B[0x1D];
    s32 clip;
    s32 frame;
    f32 camera_x;
    f32 camera_z;
    f32 camera_rot[3];
    u8 pad_44[0x14];
} ActorWorkDebugAnim;

/* An enemy that strafes around its target in hops: the hops left and the factor its velocity
   keeps per frame between hops (Strafe_HopAroundTarget). */
typedef struct ActorWorkStrafe {
    u8 pad_00[0xF];
    s8 track_target;
    s32 hops_left;
    u8 pad_14[0x1C];
    f32 damping;
    u8 pad_34[0x24];
} ActorWorkStrafe;

/* Actors whose spells are beamed from a point of theirs: the point (the beam spell kind 0x23
   reads it when the owner of the spell is its source). */
typedef struct ActorWorkBeamOrigin {
    u8 pad_00[0x2C];
    f32 *beam_origin;
    u8 pad_30[0x28];
} ActorWorkBeamOrigin;

/* The wind zone (wind_zone_*): the push strength at its source, the half width of the zone
   and its depth along the zone's facing (the push falls off linearly across both), and the
   drift it has given the camera, slowed every frame. */
typedef struct ActorWorkWind {
    u8 pad_00[0x2C];
    s32 unk_2C;
    u8 pad_30[0x8];
    f32 strength;
    f32 half_width;
    f32 unk_40;
    f32 depth;
    f32 drift_x;
    f32 drift_z;
    u8 pad_50[0x8];
} ActorWorkWind;

typedef struct ActorAuxSfx {
    u8 pad_00[0x150];
    u8 sfx_params[11][2];
    u8 pad_166[0x2];
} ActorAuxSfx;

typedef struct ActorAuxEvent {
    u8 pad_00[0x151];
    s8 ai_kind;
    u8 pad_152[0x2];
    u8 flyer_timer;
    u8 pad_155[0x1];
    s8 move_slot;
    u8 pad_157[0xD];
    void (*event_fn)(ActorCtrl *ctrl, u16 event_flags);
} ActorAuxEvent;

typedef struct ActorAuxParam {
    u8 pad_00[0x154];
    s8 sub_param;
    u8 pad_155[0x13];
} ActorAuxParam;

enum {
    WEAPON_HIT_IGNORE = 0,
    WEAPON_HIT_DAMAGE = 1,
    WEAPON_HIT_NO_DAMAGE = 2
};

/* Two successive samples of the same endpoint of the swinging weapon. */
typedef struct {
    f32 hit_pos[4];
    f32 previous_pos[4];
    u16 weapon_flags;
} ModelDamageInfo;

/* The controller of one actor (elements of active_actor_slots, 0x180 bytes each): its model
   instance, the step machine (timer, state, handlers), motion, links to parent and child
   controllers and the target. Two areas are used differently per kind of actor: `work` and
   `aux` are laid out by the ActorWork* / ActorAux* records, one per layout. */
struct ActorCtrl {
    ModelInstance *actor;
    u16 entity_id;
    u8 bit_index;
    u8 active;
    u8 work[0x4C];
    f32 floor_height;
    /* Collision tests read the two low flags as part of one doubleword. */
    union {
        struct {
            u8 falling;
            u8 climbing;
            u8 flags;
            u8 step_mode;
            s16 reset_flag;
            s16 climb_frames;
        } fields;
        u64 bits;
    } motion;
    u8 unk_60;
    u8 mark_expired;
    u8 unk_62;
    u8 unk_63;
    s16 health;
    s16 hit_damage;
    s16 player_damage;
    s16 unk_6A;
    s16 step_timer;
    s16 step_state;
    s16 prev_step_timer;
    s16 prev_step_state;
    s16 wait_timer;
    u64 sub_flag_a : 1;
    u64 sub_flag_b : 1;
    u64 unk_76_2 : 1;
    u64 unk_76_3 : 13;
    u8 unk_78;
    /* the sound slot of its looping voice (0x50: none); an array: the init clears it in a loop */
    u8 voice_id[1];
    u16 spell_mark;
    u16 unk_7C;
    s16 spell_rank;
    f32 anchor_pos[4];
    f32 velocity[4];
    f32 fly_dir[4];
    f32 gravity;
    f32 push_scale;
    ActorStepFn step_fn;
    ActorStepFn prev_step_fn;
    void *on_update;
    void *on_hit_a;
    void *on_hit_b;
    void *on_damage;
    s32 (*on_weapon_hit)(ActorCtrl *ctrl, ModelDamageInfo *damage);
    s32 (*on_check_guard)(ActorCtrl *ctrl, struct Spell *spell, struct SpellHitInfo *hit);
    void (*on_alert)(ActorCtrl *ctrl, struct Spell *spell, struct SpellHitInfo *hit);
    void *on_in_range;
    void *unk_E0;
    f32 sight_range;
    struct ActorCtrl *parent;
    struct ActorCtrl *child;
    struct ActorCtrl *sibling;
    u8 pad_F4[4];
    void *unk_F8;
    u8 pad_FC[4];
    s16 status_timers[8];
    f32 target_a[4];
    f32 cam_rot[4];
    f32 *target_pos;
    f32 *target_rot;
    ActorTargetRange target_range;
    u8 aux[0x18];
    u8 pad_168[0x18];
};

/* A kind's record in the work or aux area overlays the controller (its members sit at
   controller offsets) and is reached through a cast of the controller pointer. Not a union in
   ActorCtrl: ee-gcc lets an access through a union alias everything, and an access through
   &ctrl->work takes the address apart; both schedule differently from retail
   (sentry_scout_update, map_w46_f_patrol_swoop). */
#define ACTOR_WORK(ctrl, type) ((type *)(ctrl))
#define ACTOR_AUX(ctrl, type) ((type *)(ctrl))
/* 0x58..0x5F as one word: bits 16..23 are `flags` */
#define ACTOR_STATUS_BITS(ctrl) ((ctrl)->motion.bits)
/* 0x70..0x77 as one word: bits 48 and 49 are sub_flag_a and sub_flag_b */
#define ACTOR_ACTION_BITS(ctrl) (*(u64 *)&(ctrl)->prev_step_timer)

/* The controllers of the actors on the stage, and the player's. */
extern ActorCtrl active_actor_slots[0x40];
extern ActorCtrl player_actor_slot;
extern ModelInstance player_actor_data;
/* The entity model pool, set up by System_Init. */
extern ModelInstance entity_model_slots[0x100];
/* The stage environment models (StageControl.slot_count of them). */
extern ModelInstance *stage_model_slots;
extern ModelInstance *stage_prop_model_slots;
/* The stage actor models. */
extern ModelInstance *stage_actor_model_slots;
/* The stage's item models (StageControl.item_count of them): hidden once taken, and the
   templates item drops are copied from. */
extern ModelInstance *stage_item_model_slots;
/* The linked models of the stage models and of the stage actors (ModelInstance.linked_model). */
extern ModelInstance *stage_linked_model_slots;
extern ModelInstance *stage_actor_linked_slots;

/* A model's actor data (ModelInstance.data): its entity id, the s16 stats the damage code reads
   by index (DamageTarget.resist_table points at stats; how far it reads is not
   known), the experience and MP it gives when killed, its starting health and 32 sound ids
   (each entry also carries a bone tag: kind in bits 13..15, bone index in bits 0..7). */
/* One status effect an attack can inflict: the chance out of 256 and the timer it sets. */
typedef struct ActorAttackStatus {
    s16 chance;
    s16 duration;
} ActorAttackStatus;

/* Actor attacks also use the eighth element word as the hit sound. */
typedef struct ActorAttack {
    union {
        s16 power[8];
        struct {
            s16 power[7];
            s16 hit_se;
        } actor;
    } elements;
    ActorAttackStatus status[8];
} ActorAttack;

struct ActorData {
    f32 radius;
    f32 height;
    u8 unk_08; /* bits 0 and 1 set: the controller starts with flags bits 0 and 1 clear */
    u8 pad_09;
    u8 entity_id;
    u8 pad_0B;
    f32 tune_scale; /* the model's tune_scale, when not zero */
    ActorAttack attacks[8];
    s16 stats[8];
    s16 exp_reward;
    s16 init_hp;
    s16 sfx_ids[32];
    u16 status_resist_mask;
    s16 unk_1E6;
    f32 shadow_scale;
    s16 mp_reward;
    u8 pad_1EE[0x12];
};

extern ActorData *actor_data_table;

/* The spell target check reads only the low byte of the resistance mask. */
#define ACTOR_STATUS_RESIST_LOW(data) (*(u8 *)&(data)->status_resist_mask)

/* The parameters of a kind of spell (Spell.meta; spell_def_table holds them, 0x40 bytes each):
   its id, hit shapes (kind and radius/height of two volumes), range, speed, whether the owner
   may cast it and its MP cost. */
typedef struct SpellParams {
    u16 spell_id;
    u8 shape_a;
    u8 shape_b;
    f32 radius_a;
    f32 height_a;
    f32 radius_b;
    f32 height_b;
    f32 range;
    f32 speed;
    u8 pad_1C[4];
    u16 turn_rate;
    u8 pad_22[2];
    u8 model_ids[8];
    u8 enabled;
    u8 mp_cost;
    u8 pad_2E[0x12];
} SpellParams;

extern SpellParams *spell_def_table;

typedef struct SpellWorkVel {
    u8 pad_00[0x24];
    Particle *active_slot;
    u8 pad_28[0x8];
    f32 vel[4];
    u8 pad_40[0x10];
} SpellWorkVel;

typedef struct SpellWorkFall {
    u8 pad_00[0x30];
    f32 move_speed;
    f32 vel_y;
    f32 gravity;
    f32 burst_scale;
    u8 pad_40[0xC];
    f32 charge;
} SpellWorkFall;

/* Kinds with a size: the pillar spell eases it toward its full size, the trail emitter spreads
   its sprites across it. */
typedef struct SpellWorkScale {
    u8 pad_00[0x30];
    f32 scale;
    u8 pad_34[0x1C];
} SpellWorkScale;

typedef struct SpellWorkDrift {
    u8 pad_00[0x30];
    f32 speed;
    f32 drag;
    f32 scale;
    u8 pad_3C[0x14];
} SpellWorkDrift;

typedef struct SpellWorkTimed {
    u8 pad_00[0x24];
    void *active_slot;
    u8 pad_28[0x8];
    f32 move_speed;
    s32 phase_timer;
    u8 pad_38[0x4];
    f32 radius;
    s32 dir_mode;
    u8 pad_44[0x4];
    s32 extra_a;
    s32 extra_b;
} SpellWorkTimed;

typedef struct SpellWorkEmit {
    u8 pad_00[0x24];
    s32 branch_chance;
    u8 pad_28[0x18];
    f32 radius_scale;
    f32 thickness;
    f32 seg_length;
    u8 pad_4C[0x4];
} SpellWorkEmit;

typedef struct SpellWorkMove {
    u8 pad_00[0x24];
    Particle *active_slot;
    Particle *effect;
    u8 pad_2C[0x4];
    f32 move_speed;
    u8 pad_34[0x8];
    f32 radius;
    f32 dir[4];
} SpellWorkMove;

/* Kinds that wander toward a point: the frames they may seek (0: no limit), their speed, the
   point, the distance (in 64ths) that counts as arrived and the scale of their hit test. */
typedef struct SpellWorkSeek {
    u8 pad_00[0x28];
    s32 seek_frames;
    u8 pad_2C[0x4];
    f32 move_speed;
    f32 target[3];
    u8 pad_40[0x8];
    f32 arrive_dist;
    f32 hit_scale;
} SpellWorkSeek;

/* Kinds that place points on a sphere round them: the two angles, turned every frame. */
typedef struct SpellWorkSphere {
    u8 pad_00[0x44];
    f32 pitch;
    f32 yaw;
    u8 pad_4C[0x4];
} SpellWorkSphere;

/* Kinds that turn two angles every frame and draw sprites at them (the hover orb). */
typedef struct SpellWorkSpin {
    u8 pad_00[0x48];
    f32 spin_a;
    f32 spin_b;
} SpellWorkSpin;

/* Kinds that roll with their turn: the yaw of the frame before. */
typedef struct SpellWorkBank {
    u8 pad_00[0x4C];
    f32 prev_yaw;
} SpellWorkBank;

typedef struct SpellWorkSlot {
    u8 pad_00[0x24];
    s32 unk_24;
    u8 pad_28[0x28];
} SpellWorkSlot;

typedef struct SpellWorkFanBolt {
    u8 pad_00[0x2C];
    union {
        struct {
            u32 : 6;
            u32 armed : 1;
            u32 drawn : 1;
            u32 : 24;
        } bits;
        u32 word;
    } ring;
    u8 pad_30[0x20];
    /* The flag test reads a doubleword and needs the alignment of Spell. */
} __attribute__((aligned(8))) SpellWorkFanBolt;

/* The sky strike spell: the target it struck last and the height it started from. */
typedef struct SpellWorkSky {
    u8 pad_00[0x24];
    ActorCtrl *struck_target;
    u8 pad_28[0x14];
    f32 origin_y;
    u8 pad_40[0x10];
} SpellWorkSky;

/* The vortex spell: the two sizes of the ring it draws (func_001A4A68), grown and shrunk by its
   states. */
typedef struct SpellWorkVortex {
    u8 pad_00[0x3C];
    f32 unk_3C;
    f32 unk_40;
    u8 pad_44[0xC];
} SpellWorkVortex;

/* The wave spells' work: the floor height under the spell and the two spin angles of its
   emitters (WaveSpell_OrbitPointPair). */
typedef struct SpellWorkWave {
    u8 pad_00[0x40];
    f32 max_height;
    f32 spin_a;
    f32 spin_b;
    u8 pad_4C[0x4];
} SpellWorkWave;

/* The kind-9 initialiser copies the spawn block, including the two beam endpoints. */
typedef struct SpellWorkBeam {
    u8 pad_00[0x30];
    f32 start[3];
    f32 end[3];
    u8 pad_48[8];
} SpellWorkBeam;

typedef struct SpellExtraHits {
    u8 pad_00[0x80];
    u8 hit_bits[32];
} SpellExtraHits;

typedef struct SpellExtraWords {
    u8 pad_00[0x80];
    u32 extra[8];
} SpellExtraWords;

/* The spark emitter (kind 0x2A): its init copies the spawn parameters and their extra floats
   over the record from max_timer on (item_w44_c_copy_block64); the update spawns a spark
   every  frames with them. */
typedef struct SpellSparkEmitter {
    u8 pad_00[0x10];
    s32 unk_10;
    s32 interval;
    s32 life;
    u8 pad_1C[0x14];
    f32 scale;
    f32 extra_00;
} SpellSparkEmitter;

/* Kinds that keep the handle of an effect they spawned where the others keep `state`. */
typedef struct SpellEffectState {
    u8 pad_00[0x10];
    s32 remove_flag;
    u8 pad_14[0x4];
    Particle *effect;
} SpellEffectState;

/* Kinds whose target is another spell (a homing or absorbing spell). */
typedef struct SpellTargetSpell {
    u8 pad_00[0x20];
    struct Spell *target_spell;
} SpellTargetSpell;

/* Kinds whose target is a spell or an actor controller, read as either. */
typedef struct SpellTargetAny {
    u8 pad_00[0x20];
    void *target_any;
} SpellTargetAny;

/* One spell or effect instance (menu_spell_slots, 0xA0 bytes each): its timers and state, the
   actor that cast it and the one it targets, position and rotation, its attack and parameters.
   The area `work` is laid out per kind of spell by the SpellWork* records and `extra` by the
   SpellExtra* records (reached with SPELL_WORK / SPELL_EXTRA, as for ActorCtrl). */
typedef struct Spell {
    u16 active;
    u16 spell_id;
    u32 timer;
    ActorCtrl *owner;
    u32 flags;
    s32 max_timer;
    s32 sub_timer;
    s32 state;
    s32 phase_timer;
    ActorCtrl *target;
    u8 work[0x2C];
    f32 pos[4];
    f32 rot[4];
    ActorAttack *attack;
    SpellParams *meta;
    s8 active_flag;
    u8 pad_79[2];
    s8 se_slot;
    u8 pad_7C[4];
    u8 extra[0x20];
    /* 8-aligned: whole-record copies are ld/sd pairs (InvisibleSpell_Init) */
} __attribute__((aligned(8))) Spell;

/* A spell kind's init, update or state function; its tables are called as
   `table[spell->state](spell)` and nothing reads a result. */
typedef void (*SpellStateFunc)(Spell *spell);
/* A move step of effect_spell_state_funcs (menu_spell_move_3d, _ground, _gravity): its
   result says how the move ended, and the update functions branch on it. */
typedef s32 (*SpellMoveFn)(Spell *spell);
/* A function a kind picks to burst at a point (spell kind 0x15 picks one of its table at random). */
typedef void (*SpellBurstFn)(Spell *spell, f32 *pos);

/* The hit report a spell's hit callbacks get with the spell (a scratchpad record built by
   Spell_CheckHits): where the spell hit. */
typedef struct SpellHitInfo {
    f32 spell_pos[4];
    f32 pos[4];
    u16 spell_id;
} SpellHitInfo;

#define SPELL_HIT_INFO ((SpellHitInfo *)0x70000000)

typedef s32 (*SpellHitTestFn)(Spell *spell, ActorCtrl *target);

#define SPELL_WORK(spell, type) ((type *)(spell))
#define SPELL_EXTRA(spell, type) ((type *)(spell))
/* the overlay records outside the two areas (SpellEffectState, SpellTarget*) */
#define SPELL_AS(spell, type) ((type *)(spell))
/* the halves of `flags` as the menu and some effects read them */
#define SPELL_FLAGS_LO(spell) (((u16 *)&(spell)->flags)[0])
#define SPELL_FLAGS_HI(spell) (((u16 *)&(spell)->flags)[1])
/* kinds that keep their damage where others keep a pointer to their parameters */
#define SPELL_DAMAGE(spell) (*(s32 *)&(spell)->meta)

/* The spell and effect pool. */
extern Spell menu_spell_slots[0x200];

/* A local base preserves the address order used by the stage spell setup. */
static inline SpellParams *Spell_GetParamsInline(s32 index) {
    SpellParams *table = spell_def_table;

    return &table[index];
}
#endif
