#include "common.h"
#include "particle.h"
#include "game/effect.h"
#include "game/map_object.h"
#include "game/math.h"

/* Kinds 44 and 45 (inits mapobj_act_a_init_fade_on/off): fly along yaw_idx, sink from base_y,
   spin, grow and fade. */
void Particle_UpdateSink(Particle *particle) {
    ParticleWorkSink *sink;
    f32 sin_yaw;
    f32 cos_yaw;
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

    sink = PARTICLE_WORK(particle, ParticleWorkSink);
    sin_yaw = sin_cos_table[particle->yaw_idx];
    cos_yaw = sin_cos_table[particle->yaw_idx + 0x400];
    particle->pos[0] -= sink->speed * sin_yaw;
    particle->pos[2] -= sink->speed * cos_yaw;
    mapobj_act_a_update_height(particle);
    particle->rot[2] += sink->spin;
    sink->speed += sink->accel;
    particle->rot[2] -=
            (particle->rot[2] > PI) ? TWO_PI : ((particle->rot[2] < -PI) ? -TWO_PI : 0.0f);
    particle->scale[0] += (sink->axis_flags & 2) ? 0.0f : sink->grow;
    particle->scale[1] += (sink->axis_flags & 4) ? 0.0f : sink->grow;
    particle->scale[2] += (sink->axis_flags & 8) ? 0.0f : sink->grow;
    if (!(sink->axis_flags & 1)) {
        if (particle->timer > (u32)particle->fade_start) {
            sum_r = particle->color[0] + sink->color_step[0];
            if (!(sum_r < 255.0f)) {
                clamped = 255.0f;
            } else {
                clamped = sum_r;
            }

            particle->color[0] = clamped;
            sum_g = particle->color[1] + sink->color_step[1];
            if (!(sum_g < 255.0f)) {
                clamped = 255.0f;
            } else {
                clamped = sum_g;
            }

            particle->color[1] = clamped;
            sum_b = particle->color[2] + sink->color_step[2];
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
                sink->color_step[0] = red * inv;
                sink->color_step[1] = green * inv;
                sink->color_step[2] = blue * inv;
            }

            dif_r = red - sink->color_step[0];
            if (!(dif_r > 0.0f)) {
                floored = 0.0f;
            } else {
                floored = dif_r;
            }

            particle->color[0] = floored;
            dif_g = green - sink->color_step[1];
            if (!(dif_g > 0.0f)) {
                floored = 0.0f;
            } else {
                floored = dif_g;
            }

            particle->color[1] = floored;
            dif_b = blue - sink->color_step[2];
            value = dif_b;
            if (!(dif_b > 0.0f)) {
                value = 0.0f;
            }

            particle->color[2] = value;
        }
    }
}
