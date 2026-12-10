/* Map object / spell particle action helpers (0x0015E118 - 0x0015E727). */
#include "common.h"
#include "map_object/mapobj_act_a.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/map_object.h"

void mapobj_act_a_spawn_burst(Particle *particle) {
    f32 pos[4];
    Vec4 scale;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    scale = D_00354DB0;
    if ((particle->fade_start & 7) == 0) {
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = DEG_TO_RAD(60.0f);
        effect_particle_extra.color[1] = 192.0f;
        effect_particle_extra.color[0] = 192.0f;
        effect_particle_extra.color[2] = 64.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.75f) + 0.75f;
        Vector_Copy(pos, particle->pos);
        pos[0] += 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        pos[1] += 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        pos[2] += 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        Particle_Spawn(0x22, 0x10, pos, particle->rot, &scale, particle->color);
    }
}

s32 mapobj_act_a_steer_toward(Particle *particle, f32 *target_pos, f32 *rot) {
    ParticleWorkArcBolt *arc;
    f32 step_vel[4];
    f32 dist;
    f32 jitter;
    f32 angle_x;
    f32 angle_y;

    arc = PARTICLE_WORK(particle, ParticleWorkArcBolt);
    memset(step_vel, 0, sizeof(step_vel));
    step_vel[3] = 1.0f;
    step_vel[0] = arc->vel[0];
    step_vel[1] = arc->vel[1];
    step_vel[2] = arc->vel[2];
    Effect_TurnToward(target_pos, rot, step_vel, PI);
    dist = Vec_Distance3D(step_vel, target_pos);
    if (arc->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * HALF_PI) / arc->speed;
    }

    if ((dist < (particle->scale[2] * 50.0f)) ||
            ((particle->fade_start > arc->max_steps) && (arc->max_steps != 0))) {
        arc->mode &= 0xF0;

        return 1;
    }

    angle_x = rot[0] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[0] = angle_x;
    angle_x -= (angle_x > PI) ? TWO_PI : ((angle_x < -PI) ? -TWO_PI : 0.0f);
    rot[0] = angle_x;
    angle_y = rot[1] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[1] = angle_y;
    rot[1] = angle_y - ((angle_y > PI) ? TWO_PI : ((angle_y < -PI) ? -TWO_PI : 0.0f));

    return 0;
}

void mapobj_act_a_offset_orbit_pos(Particle *particle, ParticleExtra *extra) {
    f32 delta[4];
    f32 half_dist;
    f32 angle;

    memset(delta, 0, sizeof(delta));
    delta[3] = 1.0f;
    delta[0] = extra->unk_04;
    delta[1] = extra->unk_08;
    delta[2] = extra->unk_0C;
    half_dist = (f32)((f64)Vec_Distance3D(delta, particle->pos) * 0.5);
    Vector_Subtract(delta, delta, particle->pos);
    angle = atan2f(-delta[0], -delta[2]);
    angle += DEG_TO_RAD(30.0f) - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * DEG_TO_RAD(60.0f));
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    extra->unk_04 = particle->pos[0] - (half_dist * sinf(angle));
    extra->unk_08 = particle->pos[1];
    extra->unk_0C = particle->pos[2] - (half_dist * cosf(angle));
}

void mapobj_act_a_init_fade_on(Particle *particle) {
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
    particle->sub_state = 1;
}
