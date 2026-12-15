#include "common.h"
#include "particle.h"
#include "game/effect.h"

/* Kind 15: swell on y (up to 64) while rolling and fading. */
void Particle_UpdateSwell(Particle *particle) {
    ParticleWorkSwell *swell;
    f32 red;
    f32 green;
    f32 blue;
    f32 inv;
    f32 sum_r;
    f32 sum_g;
    f32 sum_b;
    f32 dif_r;
    f32 dif_g;
    f32 dif_b;
    f32 clamped;
    f32 floored;
    f32 value;

    swell = PARTICLE_WORK(particle, ParticleWorkSwell);
    swell->grow += swell->grow_accel;
    particle->scale[1] += (particle->scale[1] < 64.0f) ? swell->grow : 0.0f;
    particle->rot[2] += swell->roll;
    particle->rot[2] -=
            (particle->rot[2] > PI) ? TWO_PI : ((particle->rot[2] < -PI) ? -TWO_PI : 0.0f);
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + swell->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + swell->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + swell->color_step[2];
        if (!(sum_b < 255.0f)) {
            value = 255.0f;
        } else {
            value = sum_b;
        }

        particle->color[2] = value;
    } else {
        red = particle->color[0];
        green = particle->color[1];
        blue = particle->color[2];
        if (particle->timer == (u32)particle->fade_start) {
            inv = 1.0f / (f32)particle->fade_start;
            swell->color_step[0] = red * inv;
            swell->color_step[1] = green * inv;
            swell->color_step[2] = blue * inv;
        }

        dif_r = red - swell->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - swell->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - swell->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}

void Particle_InitSpinGrow(Particle *particle) {
    s32 duration;
    f32 base;
    f32 span;

    duration = particle->duration;
    base = particle->scale[0];
    span = (f32)(duration - particle->fade_start);
    particle->sub_state = 1;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->grow =
            (particle->scale[1] - base) / (f32)duration;
    particle->scale[1] = base;
    particle->scale[2] = base;
    particle->color[3] = 128.0f;
    particle->timer = duration;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[0] =
            (PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[0] - particle->color[0]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[1] =
            (PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[1] - particle->color[1]) /
            span;
    PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[2] =
            (PARTICLE_WORK(particle, ParticleWorkGrowSpin)->color_step[2] - particle->color[2]) /
            span;
}

/* Kind 16: grow on the axes the flags allow (bit 4: stay behind the player) while rolling and
   fading. */
void Particle_UpdateGrowRoll(Particle *particle) {
    ParticleWorkGrowSpin *spin;
    f32 red;
    f32 green;
    f32 blue;
    f32 inv;
    f32 sum_r;
    f32 sum_g;
    f32 sum_b;
    f32 dif_r;
    f32 dif_g;
    f32 dif_b;
    f32 clamped;
    f32 floored;
    f32 value;

    spin = PARTICLE_WORK(particle, ParticleWorkGrowSpin);
    if (spin->axis_flags & 0x10) {
        effect_fx_snap_behind_player(particle);
    }

    particle->scale[0] += (spin->axis_flags & 2) ? 0.0f : spin->grow;
    particle->scale[1] += (spin->axis_flags & 4) ? 0.0f : spin->grow;
    particle->scale[2] += (spin->axis_flags & 8) ? 0.0f : spin->grow;
    particle->rot[2] += spin->roll;
    particle->rot[2] -=
            (particle->rot[2] > PI) ? TWO_PI : ((particle->rot[2] < -PI) ? -TWO_PI : 0.0f);
    if (particle->timer > (u32)particle->fade_start) {
        sum_r = particle->color[0] + spin->color_step[0];
        if (!(sum_r < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_r;
        }

        particle->color[0] = clamped;
        sum_g = particle->color[1] + spin->color_step[1];
        if (!(sum_g < 255.0f)) {
            clamped = 255.0f;
        } else {
            clamped = sum_g;
        }

        particle->color[1] = clamped;
        sum_b = particle->color[2] + spin->color_step[2];
        if (!(sum_b < 255.0f)) {
            value = 255.0f;
        } else {
            value = sum_b;
        }

        particle->color[2] = value;
    } else {
        red = particle->color[0];
        green = particle->color[1];
        blue = particle->color[2];
        if (particle->timer == (u32)particle->fade_start) {
            inv = 1.0f / (f32)particle->fade_start;
            spin->color_step[0] = red * inv;
            spin->color_step[1] = green * inv;
            spin->color_step[2] = blue * inv;
        }

        dif_r = red - spin->color_step[0];
        if (!(dif_r > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_r;
        }

        particle->color[0] = floored;
        dif_g = green - spin->color_step[1];
        if (!(dif_g > 0.0f)) {
            floored = 0.0f;
        } else {
            floored = dif_g;
        }

        particle->color[1] = floored;
        dif_b = blue - spin->color_step[2];
        value = dif_b;
        if (!(dif_b > 0.0f)) {
            value = 0.0f;
        }

        particle->color[2] = value;
    }
}

static inline u16 Model_FindActivePartInline(ModelInstance *model) {
    s32 i;

    for (i = 0; i < model->part_count; i++) {
        if (model->bones[i].hidden == 1) {
            return i;
        }
    }

    return 0x270F;
}

void Particle_InitPartCycleFlipPitch(Particle *particle) {
    s32 part;

    particle->sub_state = 0;
    particle->timer = particle->duration;
    Model_NumberPartsInline(particle->model);
    part = Model_FindActivePartInline(particle->model);
    PARTICLE_WORK(particle, ParticleWorkPartCycle)->part = part;
    if (part == 0x270F) {
        particle->active = 0;
    } else {
        particle->rot[0] = -particle->rot[0];
    }
}
