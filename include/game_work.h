#ifndef ER_GAME_WORK_H
#define ER_GAME_WORK_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef enum {
    ACCESSORY_ANIMATED_SWORD = 0x1,
    ACCESSORY_POWER_OF_BRANCH = 0x2,
    ACCESSORY_BURN_EDGE = 0x4,
    ACCESSORY_FORTUNE = 0x8,
    ACCESSORY_ENLIGHTENMENT = 0x10,
    ACCESSORY_SACRIFICE = 0x20,
    ACCESSORY_POWER_OF_SEEK = 0x40,
    ACCESSORY_CLARITY = 0x100,
    ACCESSORY_POWER_OF_TIME = 0x200,
    ACCESSORY_RING_OF_INSIGHT = 0x400,
    ACCESSORY_POWER_OF_GROWTH = 0x800,
    ACCESSORY_TRUE_SIGHT = 0x1000,
    ACCESSORY_CREATE_LIFE = 0x2000,
    ACCESSORY_DARK_PACT = 0x4000
} AccessoryFlag;

/* The game's persistent state block (game_work_state): the player's stats, options and
   story flags. */
typedef struct {
    s16 level;
    u8 pad_02[2];
    s16 cur_hp;
    s16 max_hp;
    s16 cur_mp;
    s16 max_mp;
    s32 exp;
    u8 pad_10[4];
    s16 ring_charge; /* the equipped ring's charge in percent, -1 while magic is sealed */
    s16 ring_charge_frames; /* the frames the equipped ring takes to charge fully */
    s32 next_exp;
    u8 volume[2]; /* the BGM and sound-effect volume options, 0 to 32 */
    u8 sound_mono; /* the sound output option: 0 stereo, 1 mono */
    u8 button_config; /* the controller configuration (button layout) option */
    s16 elem_power[8]; /* elem_levels plus the equipped rings' bonuses */
    s16 elem_levels[8];
    s16 unk_40[16];
    u32 ring_seen_bits[4]; /* a bit per ring id from 300, set when one is gained */
    s8 walk_bob; /* the Walk effect option: nonzero adds the up/down motion */
    s8 rumble_enabled;
    s8 ring_window_always; /* the Ring Display option: nonzero always shows the ring window */
    s8 pressure_mode;
    s8 pressure_level; /* the analog button sensitivity option, 0 to 15 */
    s8 gauge_fade; /* the Status Gauge Visibility option, 0 to 90 in steps of 5 */
    u8 prev_pressure_mode;
    u8 pad_77[9];
    s16 ring_charge_count; /* frames charged so far, up to ring_charge_frames */
    u8 pad_82[6];
    s64 regen_frames; /* frames counted for the HP and MP regeneration of the equipment */
    s16 unk_90[8];
    u8 pad_A0[0xC4];
    u8 se_voice_load_failed; /* the stage sound effect voice failed to load */
    u8 bgm_voice_load_failed; /* the stage BGM voice failed to load */
    u8 sound_free_failed; /* freeing the stage sound banks failed */
    u8 bgm_free_failed; /* freeing the stage BGM banks failed */
    u8 pad_168[0x98];
    s32 message_result;
    s32 previous_message_result;
    u8 boot_flags[4];
    u16 damage_flash; /* frames left of the red damage flash */
    u16 pending_damage;
    s16 cur_area; /* the stage area the player is in */
    u8 pad_212;
    s8 clock_pause_a;
    s8 clock_pause_b;
    s8 fade_mode; /* 0 none; 1, 2, 3: the full-screen fade Stage_DrawTranslucentModelsAndOverlays draws */
    s16 fade_level; /* 0 to 0xFF, the fade quad colour (2: 0xFF minus it) */
    s8 fade_speed; /* added to fade_level each frame */
    s8 active_stage_layer;
    s8 cam_anchor_flag_a;
    u8 cam_anchor_flag_b;
    s8 unk_21C;
    u8 unk_21D;
    u8 unk_21E;
    u8 pad_21F;
    ActorAttack player_attack;
    u8 pad_250[0x10];
    u8 equipped_ring_count; /* the equip handler can count the same byte five times */
    u8 ring_slot; /* the selected slot of equipped_rings */
    u8 equipped_rings[10];
    s8 ring_menu_open_timer;
    s8 menu_request; /* a menu screen the main loop runs until it closes (1 menu, 0xA shop) */
    s16 active_item; /* the selected item id; cleared when its count drops to zero */
    s16 previous_area;
    s16 status_timers[8]; /* per status effect (0 = poison); nonzero while it lasts */
    u16 fall_damage; /* landing and floor damage added to pending_damage */
    s8 dialog_trigger;
    s8 walk_exp_countdown; /* walk cycles left until the next experience point (mode flag 0x800) */
    u8 pad_286[2];
    u32 accessory_flags;
    u16 carried_damage; /* copied into fall_damage and cleared at frame start */
    s16 dialog_id;
    s32 unk_290;
    s8 overlay_queue[4];
    u8 pad_298[0x268];
} GameWork;

/* The scripted camera path (PlayerRenderWork.cam_path, Script_MoveCameraTo): the camera travels to
   target, speeding up for its first frames and slowing down near it, and turns towards the target
   (or look_at while look_active) the same way. */
typedef struct CameraPath {
    u8 active;
    u8 mode;
    u8 look_active;
    u8 unk_03;
    u8 pad_04[4];
    f32 speed;
    f32 turn_speed;
    f32 target[4];
    f32 look_at[4];
    f32 turn_speed_min;
    f32 turn_accel;
    s32 turn_ramp;
    u8 pad_3C[4];
} CameraPath;

/* The order is fixed by the player record in the save image. */
typedef enum {
    AURA_BLESS,
    AURA_INVISIBLE,
    AURA_PROTECT,
    AURA_ORBITER,
    AURA_TIMER_COUNT
} AuraTimerSlot;

/* The player's view and body state (player_render_work, zeroed and saved as 0x80 words): the
   camera matrix and vectors, the platform the player stands on, body radius and height, the
   eye height, button masks, the four aura timers and the hit recoil and rumble state. */
typedef struct PlayerRenderWork {
    sceVu0FMATRIX camera_matrix;
    f32 anchor_pos[4];
    f32 anchor_rot[4];
    f32 fly_velocity[4];
    f32 fog_scroll_delta[3];
    u8 pad_7C[4];
    sceVu0FVECTOR cam_vec_a;
    sceVu0FVECTOR cam_vec_b;
    /* step counters of the free-fly camera (signed, clamped, eased back to 0) */
    sceVu0IVECTOR cam_vec_c;
    sceVu0IVECTOR cam_vec_d;
    u8 pad_C0;
    u8 swings_left;
    u8 pad_C2;
    u8 platform_active; /* apply the platform displacement after moving the player */
    u8 unk_C4;
    u8 falling; /* set while the feet drop towards floor_height */
    u8 climbing; /* set while the feet rise to floor_height */
    u8 unk_C7;
    s16 walk_phase; /* 0 to 39, the walk cycle that drives walk_bob_height */
    u8 pad_CA[2];
    s16 fall_frames;
    s16 climb_frames;
    u8 pad_D0[8];
    ModelInstance *platform_actor;
    f32 radius;
    f32 height;
    f32 eye_height_offset;
    f32 walk_bob_height; /* the up and down offset of the Walk effect option */
    f32 floor_height; /* the height eye_height_offset falls or climbs to */
    u8 pad_F0;
    u8 spell_hit_flags;
    u8 pad_F2[2];
    f32 cam_dist;
    ModelInstance *interaction_target;
    struct WeaponModelData *model_data;
    CameraPath cam_path;
    u8 swing_hit_bits[0x20]; /* one bit per actor: already hit by the current weapon swing */
    u8 pickup_index;
    u8 pickup_source;
    u8 pickup_frame;
    u8 floor_kind; /* selects the death sound and can suppress the Sacrifice ring */
    s16 unk_164;
    u16 stage_floor_index; /* stage model supplying cur_area even when a prop is closer */
    u8 pad_168[4];
    s32 input_lock_frames;
    u16 death_frames; /* selects the death camera while nonzero */
    u8 accessory_id; /* the equipped accessory, 0 for none */
    u8 pad_173;
    s32 mask_174;
    s32 mask_178;
    s32 mask_17C;
    s32 mask_180;
    s32 mask_184;
    s32 mask_188;
    s32 mask_18C;
    s32 mask_190;
    s32 aura_timers[AURA_TIMER_COUNT];
    s32 items_bought; /* the item and weapon quantities bought in the gem shop, summed */
    s32 pad_mode; /* the controller mode read by the per-frame pad poll (PAD_MODE_*) */
    f32 pressure_scale;
    s8 recoil_flag_a;
    s8 recoil_flag_b;
    s16 recoil_timer;
    u8 pad_1B4[4];
    s16 rumble_power;
    s16 rumble_timer;
    s16 unk_1BC; /* counted down once per ring menu frame */
    s16 unk_1BE;
    u8 pad_1C0[0x40];
} PlayerRenderWork;

extern PlayerRenderWork player_render_work;

/* The lighting, fog, sound and shadow settings of StageControl (script_op_set_fog_range keeps a pointer to
   it): the GS clear colour, the light colour and light matrices, the fog vector the VU code
   reads, with the near and far distances in its last two words, and the fog colour. */
typedef struct StageSettings {
    f32 clear_color[4]; /* r, g, b of the GS clear colour */
    ColorRow light_color[3]; /* rows 0-2 of entity_color_matrix */
    f32 fog_vec[2];
    f32 fog_near;
    f32 fog_far;
    u32 fog_red;
    u32 fog_green;
    u32 fog_blue;
    u8 pad_5C[4];
    u8 cull_enabled;
    u8 unk_61;
    u8 profile_display;
    u8 has_ambient; /* zero: entity_color_matrix row 3 (the ambient colour) is black */
    f32 ambient[3];
    ColorRow light_matrix[3]; /* rows 0-2 of D_001F5880 */
    u8 time_of_day_light; /* nonzero: the sky, lights and fog follow the game clock */
    u8 unk_A1;
    u8 cull_distance_steps;
    u8 pad_A3;
    u8 bgm_mode; /* 1: four sequences (day and night), else one */
    u8 bgm_kind;
    s8 shadows_enabled;
    u8 pad_A7;
} StageSettings;

/* The loaded stage file's header, the stage's control record (stage_control and
   memory_arena->stage_header): how many model, prop, active actor and item slots it uses, its fog
   and fog colour, whether the profiler display is on, its sound banks and the areas each area
   sees. */
typedef struct StageControl {
    u16 slot_count;
    u16 prop_count;
    u16 active_slots;
    u16 item_count;
    u8 pad_08[0x78];
    StageSettings settings;
    /* the sound banks: 0, 1 sound effect voice header and samples; 2, 3 BGM voice; 4-7
       sequences */
    s32 sound_data[8];
    s32 sound_sizes[8];
    u8 pad_168[0x118];
    ActorInfo model_spawns[1024];
    ActorInfo prop_spawns[1024];
    ActorInfo actor_spawns[256];
    ActorInfo item_spawns[128];
    u8 pad_4C280[0x28000];
    u8 area_visible[256][32]; /* per area: the other areas whose models stay drawn, 0xFF ends */
    s16 se_map[8192]; /* per sound effect id: its sound (bank * 10000 + sound), -1 none */
    u8 pad_7A280[0x6000];
} StageControl;

typedef struct {
    s32 arena_offset;
    s32 tex_table_offset;
    u8 pad_08[8];
    StageControl control;
} StageFile;

typedef union {
    StageFile *file;
    u8 *bytes;
    u32 *script;
    StageControl *control;
} StageFileCursor;

extern StageControl *stage_control;
/* The stage file's clear colour (r, g, b as floats), fog vector and fog colour (r, g, b as
   integers), kept to restore stage_control and the GS clear colours. */
extern f32 stage_clear_color[4];
extern f32 stage_loaded_fog_vec[];
extern s32 stage_fog_color[4];
#endif
