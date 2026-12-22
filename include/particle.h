#ifndef ER_PARTICLE_H
#define ER_PARTICLE_H

#include "common.h"

/* Spawn parameters of the next particle effect, copied into the effect when it spawns. */
typedef struct {
    s32 life;
    s32 fade;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u32 ctrl;
} ParticleParams;

/* ParticleParams.ctrl by byte. */
typedef struct {
    u8 byte[4];
} ParticleCtrlBytes;

/* One byte of ParticleParams.ctrl, as the spawners that clear or set one flag reach it. */
#define PARTICLE_CTRL_BYTE(params, index) (((ParticleCtrlBytes *)&(params)->ctrl)->byte[index])

/* ParticleParams.ctrl as bit-fields: its third and top bytes as 8-bit fields. The same sb or
   lbu/ori/sb as through PARTICLE_CTRL_BYTE, scheduled differently against the stores around it
   (retail's spawners use both forms). A rewrite of the top byte loads it with lbu
   (and keeps a self-assignment). */
typedef struct {
    u32 low : 16;
    u32 byte2 : 8;
    u32 top : 8;
} ParticleCtrlBits;

#define PARTICLE_CTRL_BITS(params) ((ParticleCtrlBits *)&(params)->ctrl)

/* The spawn parameters as the screen sprite kind (0x35) reads them: the GS TEX0 register of the
   sprite where the others keep life and fade. */
typedef struct {
    u64 tex0;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u32 ctrl;
} ParticleParamsSprite;

/* The spiral particle copies the spawn flags and reads its mode from the top byte. */
typedef struct {
    u16 low;
    u16 spawn_flags : 8;
    u16 mode : 8;
} ParticleSpiralControl;

/* The second spiral kind turns the target scale into a per-frame step at spawn. */
typedef struct {
    s32 life;
    s32 fade;
    s32 radius_delay;
    s32 scale_delay;
    s32 scale_milli;
    s32 target_scale_milli;
    s32 unk_18;
    ParticleSpiralControl control;
} ParticleParamsSpiral;

typedef union {
    ParticleParams params;
    ParticleParamsSprite sprite;
    ParticleParamsSpiral spiral;
} ParticleSpawnParams;

/* The float spawn parameters that go with ParticleParams. */
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 color[3];
} ParticleExtra;

/* One particle of the particle pool (0x200 of them in memory_work_buf_primary), as
   Particle_Spawn spawns and returns it: `active` is its pool index + 1 while in use, the model
   it draws, its kind (`type` indexes the kinds' init and update callback tables), a frame
   timer, position, angles, scale and colour. Spells keep one where they track their effect.
   The area `work` is laid out per kind by the ParticleWork* records (reached with
   PARTICLE_WORK, as for ActorCtrl). */
typedef struct Particle {
    s16 active;
    u8 sub_state;
    u8 flags;
    struct ModelInstance *model;
    s32 type;
    u32 timer;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 color[4];
    s32 duration;
    s32 fade_start;
    u8 pad_58[0xC];
    s32 pitch_idx;
    s32 yaw_idx;
    u8 pad_6C[2];
    u8 spawn_flags;
    u8 pad_6F;
    u8 work[0x20];
} Particle;

/* A kind's init or update callback. */
typedef void (*ParticleFn)(Particle *particle);

/* Sprite kinds use duration and fade_start for TEX0 and the work area for texture coordinates. */
typedef struct {
    u8 pad_00[0x50];
    u64 tex0;
    u8 pad_58[0x18];
    f32 tex_uv[4];
} ParticleWorkSprite;

/* Kinds that fly along an angle: speed and its change per frame, the spin added to rot[2] per
   frame, and the cosine and sine of rot[0] (pitch) and rot[1] (yaw). */
typedef struct {
    u8 pad_00[0x70];
    f32 speed;
    f32 accel;
    f32 spin;
    f32 cos_pitch;
    f32 sin_pitch;
    f32 cos_yaw;
    f32 sin_yaw;
    u8 pad_8C[4];
} ParticleWorkMotion;

/* Kinds that fade: the colour change per frame, set up from the target colour over the frames
   from duration to fade_start. */
typedef struct {
    u8 pad_00[0x84];
    f32 color_step[3];
} ParticleWorkFade;

/* Kinds that drift toward a goal position. */
typedef struct {
    u8 pad_00[0x70];
    f32 goal[3];
    u8 pad_7C[0x14];
} ParticleWorkGoal;

/* Kinds that fall from a height to a floor and burst there: the frames since launch, the
   floor height, the launch speed and the velocity it gives along pitch_idx and yaw_idx, and the
   colour they brighten toward near the floor. */
typedef struct {
    u8 pad_00[0x5C];
    s32 floor_y;
    s32 frames;
    u8 pad_64[0xC];
    f32 speed;
    f32 vel[3];
    u8 pad_80[4];
    f32 glow_color[3];
} ParticleWorkDrop;

/* Kinds that grow as a chain of segments, each spawning the next one at a random turn from
   pitch and rot[1]: the segments still to come, the angles of the previous segment, the segment
   length per unit of scale[2], the random spread and the turn window [turn_min, turn_max]
   (beyond it the new angle is pulled halfway back to the previous one). */
typedef struct {
    u8 pad_00[0x58];
    s32 segments_left;
    u8 pad_5C[0x14];
    f32 prev_pitch;
    f32 prev_yaw;
    f32 length;
    u8 pad_7C[4];
    f32 pitch;
    f32 spread;
    f32 turn_min;
    f32 turn_max;
} ParticleWorkChain;

/* Kinds that move by a velocity set from speed and their pitch and yaw, and fade by colour_step. */
typedef struct {
    u8 pad_00[0x70];
    f32 speed;
    f32 vel[3];
    u8 pad_80[4];
    f32 color_step[3];
} ParticleWorkVelocity;

/* Kinds that grow from scale[0] to scale[1] over their duration while they spin and fade: the
   axes the growth skips (bits 1-3 for x, y, z; bit 4 keeps the particle behind the player), the
   growth per frame, the spin per frame of rot[0..2] or of rot[2] alone (roll), and the colour
   change per frame. */
typedef struct {
    u8 pad_00[0x6C];
    u32 axis_flags;
    f32 grow;
    f32 spin[3];
    f32 roll;
    f32 color_step[3];
} ParticleWorkGrowSpin;

/* Kinds that swell on y while they roll and fade: the growth of scale[1] per frame (stops at
   64) and its change, the roll per frame of rot[2] and the colour change per frame. */
typedef struct {
    u8 pad_00[0x70];
    f32 grow;
    f32 grow_accel;
    u8 pad_78[8];
    f32 roll;
    f32 color_step[3];
} ParticleWorkSwell;

/* Kinds that spawn a ring of particles of kind spawn_kind facing the camera each frame: the
   growth of the ring radius per frame, the pitch it faces, the radius and the colour change per
   frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 spawn_kind;
    u8 pad_5C[0x14];
    f32 grow;
    f32 pitch;
    u8 pad_78[8];
    f32 radius;
    f32 color_step[3];
} ParticleWorkRingBurst;

/* The orb-slot kind (48): the orb (index into forge_orb_storage) the particle drives. */
typedef struct {
    u8 pad_00[0x54];
    s32 slot;
    u8 pad_58[0x38];
} ParticleWorkOrb;

/* Kinds that fly along pitch_idx and yaw_idx at a speed that changes by accel, roll and grow
   on the axes axis_flags leaves free, and fade by colour_step. */
typedef struct {
    u8 pad_00[0x6C];
    u32 axis_flags;
    f32 speed;
    f32 accel;
    f32 roll;
    f32 grow;
    u8 pad_80[4];
    f32 color_step[3];
} ParticleWorkFlyGrow;

/* Kinds that bounce on a floor: the bounces allowed and made so far, the floor height, the flags
   (bit 8: no quarter-turn on rot[0]), the launch speed and the velocity it gives, the shrink of
   the scale per frame, and the colour change per frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 max_bounces;
    s32 floor_y;
    s32 bounces;
    u8 pad_64[8];
    u32 flags;
    f32 speed;
    f32 vel[3];
    f32 shrink;
    f32 color_step[3];
} ParticleWorkBounce;

/* Kinds that scatter: frames before they start (added to the timer), the height they start
   from, the frames since start, the mode of their end step, the launch speed and the velocity
   it gives, the scale target and the colour change per frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 delay;
    s32 start_y;
    s32 frames;
    u8 pad_64[0xB];
    u8 mode;
    f32 speed;
    f32 vel[3];
    f32 drag;
    f32 color_step[3];
} ParticleWorkScatter;

/* Kinds that circle the camera: the radius, the turn per frame and its change per frame, and
   the angle around the camera. */
typedef struct {
    u8 pad_00[0x70];
    f32 radius;
    f32 spin;
    f32 spin_accel;
    f32 angle;
    u8 pad_80[0x10];
} ParticleWorkOrbit;

/* Kinds that fall while they jitter around a centre: the floor height that ends them, the flag for
   a random roll each frame, the fall speed and its growth per frame, the centre on x and z, the
   radius of the jitter and the shrink of the scale per frame. */
typedef struct {
    u8 pad_00[0x60];
    s32 floor_y;
    u8 pad_64[0xB];
    u8 spin;
    f32 speed;
    f32 accel;
    f32 center_x;
    f32 center_z;
    f32 radius;
    f32 shrink;
    u8 pad_88[8];
} ParticleWorkFall;

/* Kinds whose scale swings around a base size: the period of the swing in frames, the base size
   and the amplitude. */
typedef struct {
    u8 pad_00[0x54];
    s32 period;
    u8 pad_58[0x30];
    f32 base;
    f32 amplitude;
} ParticleWorkScalePulse;

/* Kinds thrown along pitch_idx and yaw_idx that fall under gravity (thousandths of the base fall
   per frame), shrink and fade in, then out from fade_start on: the gravity, the flags (bit 8: no
   quarter-turn on rot[0]), the launch speed and the velocity it gives, the shrink of the scale
   per frame and the colour change per frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 gravity;
    u8 pad_5C[0x10];
    u32 flags;
    f32 speed;
    f32 vel[3];
    f32 shrink;
    f32 color_step[3];
} ParticleWorkToss;

/* Glows that rise while they grow: their life in frames, the frame from which they fade out,
   the height risen so far (in units of 16) and the rise per frame, the centre on x they jitter
   around (0: no jitter), the flags (bit 0: no colour fade) and the colour change per frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 life;
    s32 fade_start;
    s32 risen;
    s32 rise;
    s32 center_x;
    u32 flags;
    u8 pad_70[0x14];
    f32 color_step[3];
} ParticleWorkGlowRise;

/* Kinds that fly in along rot[0] for duration frames, hold for hold frames and fly back out: the
   hold, the speed and the velocity it gives per frame. */
typedef struct {
    u8 pad_00[0x54];
    s32 hold;
    u8 pad_58[0x18];
    f32 speed;
    f32 vel[3];
    u8 pad_80[0x10];
} ParticleWorkInOut;

/* Kinds that grow as a chain of segments toward a target, each spawning the next: the segments
   made so far, the row of follow-up kinds to spawn, the timer value 30 frames before the next
   segment spawns, the chance in percent against a branch segment, the segment limit (0: none),
   the mode (low nibble: spawn the next segment; high nibble: palette), the speed, the target
   position and the pitch the segment started with. */
typedef struct {
    u8 pad_00[0x54];
    s32 segments;
    s32 row;
    u8 pad_5C[4];
    s32 spawn_at;
    s32 branch_chance;
    s32 max_segments;
    u8 pad_6C[3];
    u8 mode;
    f32 speed;
    f32 target[3];
    f32 pitch;
    u8 pad_84[0xC];
} ParticleWorkBolt;

/* Kinds that spiral up around a centre (or around the camera): the frame from which the radius
   stops speeding up, the frame that starts or ends the scale change, the scale in thousandths and
   its change per frame, the mode (low nibble: scale while before (0) or after (1) scale_delay; high
   nibble: circle the camera), the radius, the centre on x and z, the turn per frame, the rise per
   frame and its change, and the radius change per frame and its change. */
typedef struct {
    u8 pad_00[0x58];
    s32 radius_delay;
    s32 scale_delay;
    s32 scale_milli;
    s32 scale_step;
    u8 pad_68[7];
    u8 mode;
    f32 radius;
    f32 center_x;
    f32 center_z;
    f32 yaw_vel;
    f32 rise;
    f32 rise_accel;
    f32 radius_vel;
    f32 radius_accel;
} ParticleWorkSpiral;

/* Kinds that drift with the wind while they grow, fade their colour and fade their alpha in: the
   launch speed and the velocity (slowed and pushed by the wind each frame), the growth of the
   scale per frame and the alpha to fade in to. */
typedef struct {
    u8 pad_00[0x70];
    f32 speed;
    f32 vel[3];
    f32 grow;
    f32 alpha_max;
    u8 pad_88[8];
} ParticleWorkDrift;

/* Kinds that glide along a heading at a speed that changes by accel, grow on the axes axis_flags
   leaves free (bits 1-3 for x, y, z; bit 0: no colour fade) and fade by colour_step. */
typedef struct {
    u8 pad_00[0x6C];
    u32 axis_flags;
    f32 speed;
    f32 accel;
    f32 heading;
    f32 grow;
    u8 pad_80[4];
    f32 color_step[3];
} ParticleWorkGlide;

/* Kinds that fly along yaw_idx and sink from a base height while they spin and grow: the base
   height, the axis flags (bit 0: no colour fade, bits 1-3: do not grow scale
   x, y, z), the speed and its change, the spin, the growth per frame, the sink and the colour
   change per frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 base_y;
    u8 pad_5C[0x10];
    u32 axis_flags;
    f32 speed;
    f32 accel;
    f32 spin;
    f32 grow;
    f32 sink;
    f32 color_step[3];
} ParticleWorkSink;

/* The vortex kind: the angle round its centre (index into sin_cos_table), the rise per frame
   and its change, the spin per frame and its change, and the radius. */
typedef struct {
    u8 pad_00[0x54];
    s32 magic_id;
    s32 started;
    u8 pad_5C[0x10];
    s32 angle_idx;
    f32 rise;
    f32 rise_accel;
    f32 spin;
    f32 spin_accel;
    f32 radius;
    u8 pad_84[4];
    f32 dist;
    f32 dist_step;
} ParticleWorkVortex;

/* Kinds that fly out along pitch_idx and yaw_idx, hang for a while, then drop under gravity and
   bounce on a floor while they fade: the frames they hang, the floor height, the launch speed and
   the velocity it gives, and the colour change per frame. */
typedef struct {
    u8 pad_00[0x58];
    s32 hold;
    s32 floor_y;
    u8 pad_60[0x10];
    f32 speed;
    f32 vel[3];
    u8 pad_80[4];
    f32 color_step[3];
} ParticleWorkFlyDrop;

/* Arc bolt kinds: the row of follow-up kinds (D_003306F8), the timer value at which (and 4 frames
   after which) the next segment spawns, the chance in percent against a branch segment, the most
   steps toward the target (fade_start counts them; 0: no limit), the palette in the high nibble
   of mode, the speed and velocity, and the pitch the bolt was spawned
   with, before init turns rot[0] around. */
typedef struct {
    u8 pad_00[0x58];
    s32 row;
    u8 pad_5C[4];
    s32 spawn_at;
    s32 branch_chance;
    s32 max_steps;
    u8 pad_6C[3];
    u8 mode;
    f32 speed;
    f32 vel[3];
    f32 base_pitch;
    u8 pad_84[0xC];
} ParticleWorkArcBolt;

/* Kinds that fly along a direction set at init (from rot[2] through an inverse matrix): the flags
   (bit 4: stay behind the player, at the distance flown so far), the speed and its change per
   frame, the direction and the colour change per frame. */
typedef struct {
    u8 pad_00[0x6C];
    u32 flags;
    f32 speed;
    f32 accel;
    f32 dir[3];
    f32 color_step[3];
} ParticleWorkFlyDir;

/* Kinds that widen from nothing to width over their life (unless keep_width is set) while their
   height swells and sinks as a half sine wave, roll and fade: the flag, the width, the height,
   the roll per frame of rot[1] and the colour change per frame. */
typedef struct {
    u8 pad_00[0x6F];
    u8 keep_width;
    f32 width;
    f32 height;
    f32 roll;
    u8 pad_7C[8];
    f32 color_step[3];
} ParticleWorkArch;

/* Kinds that grow on x and z by grow per frame while scale[1] grows by rise, which falls by
   rise_decay per frame (from rise_start to -rise_start over the duration). */
typedef struct {
    u8 pad_00[0x70];
    f32 rise_start;
    f32 grow;
    f32 rise;
    f32 rise_decay;
    u8 pad_80[0x10];
} ParticleWorkGrowRise;

/* Kinds that show one part of their model at a time and cycle the parts: the part shown last and
   the frames between two steps (0: every frame). */
typedef struct {
    u8 pad_00[0x58];
    s32 part;
    u8 pad_5C[0x13];
    u8 interval;
    u8 pad_70[0x20];
} ParticleWorkPartCycle;

/* Kinds placed on a circle: the angle (0x1000 to a turn) taken from rot[1] and the offset from
   the centre it gives. */
typedef struct {
    u8 pad_00[0x50];
    s32 angle;
    u8 pad_54[0x1C];
    f32 offset[4];
    u8 pad_80[0x10];
} ParticleWorkCircleSpot;

/* Floating ember angle into sin_cos_table, horizontal sway and vertical speed. */
typedef struct {
    u8 pad_00[0x54];
    s32 phase;
    u8 pad_58[0x18];
    f32 sway_x;
    f32 sway_z;
    f32 rise;
    u8 pad_7C[0x14];
} ParticleWorkEmber;

#define PARTICLE_WORK(particle, type) ((type *)(particle))

/* The parameters the next particle effect spawns with. */
extern const Vec4 particle_default_color;
extern const Vec4 particle_default_scale;
extern ParticleSpawnParams effect_particle_spawn;

/* Access through the member's address to preserve the store order of the individual records. */
#define PARTICLE_SPAWN_PARAMS(kind) (*(&effect_particle_spawn.kind))
#define effect_particle_params PARTICLE_SPAWN_PARAMS(params)

extern ParticleExtra effect_particle_extra;
/* The particle pool. */
extern Particle memory_work_buf_primary[0x200];
/* The particles in use this frame, as the draw passes collect them, and their count. */
extern Particle *D_01ADCD30[0x200];
extern s32 D_0035C48C;

void func_0010E690(void);
void Particle_DrawAll(void);

/* Where the next spawn starts looking for a free particle. */
extern s32 D_0035C1BC;
/* Init and update callbacks, indexed by kind. */
extern ParticleFn D_00330738[];
extern ParticleFn D_00330830[];
#endif
