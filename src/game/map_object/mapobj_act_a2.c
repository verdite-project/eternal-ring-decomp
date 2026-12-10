/* Map object / spell particle fade init and height helpers (0x0015E968 - 0x0015EA8F). */
#include "common.h"
#include "particle.h"
#include "game/math.h"
#include "game/map_object.h"

void mapobj_act_a_update_height(Particle *particle) {
    particle->pos[1] = (f32)PARTICLE_WORK(particle, ParticleWorkSink)->base_y -
                       (PARTICLE_WORK(particle, ParticleWorkSink)->sink * particle->scale[1]);
}

void mapobj_act_a_init_fade_off(Particle *particle) {
    ParticleWorkSink *sink;
    s32 duration;
    f32 start_scale;
    f32 fade_steps;

    sink = PARTICLE_WORK(particle, ParticleWorkSink);
    duration = particle->duration;
    start_scale = particle->scale[0];
    fade_steps = (f32)(duration - particle->fade_start);
    particle->timer = duration;
    sink->grow = (particle->scale[1] - start_scale) / (f32)duration;
    particle->scale[1] = start_scale;
    particle->scale[2] = start_scale;
    particle->scale[3] = 1.0f;
    particle->yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    sink->color_step[0] = (sink->color_step[0] - particle->color[0]) / fade_steps;
    sink->color_step[1] = (sink->color_step[1] - particle->color[1]) / fade_steps;
    sink->color_step[2] = (sink->color_step[2] - particle->color[2]) / fade_steps;
    mapobj_act_a_update_height(particle);
    particle->sub_state = 0;
}

void mapobj_act_a_noop(void) {}
