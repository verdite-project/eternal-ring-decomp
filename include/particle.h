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
   func_00158AD8 spawns and returns it: `active` is its pool index + 1 while in use, the model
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
    u8 pad_6C[4];
    u8 work[0x20];
} Particle;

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
   floor height, the launch speed and the velocity it gives along pitch_idx and yaw_idx. */
typedef struct {
    u8 pad_00[0x5C];
    s32 floor_y;
    s32 frames;
    u8 pad_64[0xC];
    f32 speed;
    f32 vel[3];
    u8 pad_80[0x10];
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

#define PARTICLE_WORK(particle, type) ((type *)(particle))

/* The parameters the next particle effect spawns with. */
extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
#endif
