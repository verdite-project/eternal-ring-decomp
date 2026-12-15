#include "common.h"
#include "particle.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

void Particle_InitChain(Particle *particle) {
    f32 pitch;

    pitch = particle->rot[0];
    particle->timer = effect_particle_params.fade;
    particle->sub_state = 0;
    PARTICLE_WORK(particle, ParticleWorkChain)->turn_max =
            TWO_PI - PARTICLE_WORK(particle, ParticleWorkChain)->turn_min;
    PARTICLE_WORK(particle, ParticleWorkChain)->pitch = pitch;
    particle->rot[0] = -pitch;
}

void Particle_UpdateChain(Particle *particle) {
    f32 pos[4];
    f32 angles[4];
    Vec4 scale;
    Vec4 color;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 length;
    s32 branched;
    f32 fade;

    branched = 0;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(angles, 0, sizeof(angles));
    angles[3] = 1.0f;
    scale = particle_default_scale;
    color = D_00354D90;
    if (PARTICLE_WORK(particle, ParticleWorkChain)->segments_left > 0 && particle->timer == 1) {
        while (1) {
            Particle_PickChainTurn(particle, angles);
            Vector_Copy(pos, particle->pos);
            Vector_Copy(scale.vec, particle->scale);
            Vector_Copy(color.vec, particle->color);
            pitch_idx =
                    (s32)((PARTICLE_WORK(particle, ParticleWorkChain)->pitch * 4096.0f) / TWO_PI) &
                    0xFFF;
            yaw_idx = (s32)((particle->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
            length = PARTICLE_WORK(particle, ParticleWorkChain)->length * particle->scale[2];
            particle->pitch_idx = pitch_idx;
            particle->yaw_idx = yaw_idx;
            pos[0] -= length * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
            pos[1] -= length * sin_cos_table[pitch_idx];
            pos[2] -= length * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
            item_w44_c_copy_block64(&particle->duration, &effect_particle_params);
            effect_particle_params.unk_08--;
            Particle_Spawn(0xB, 0x1C, pos, angles, scale.vec, color.vec);
            particle->timer = 30;
            PARTICLE_WORK(particle, ParticleWorkChain)->segments_left = 0;
            if (particle->duration < rand() % 100 || branched != 0) {
                break;
            }

            branched = 1;
        }
    } else if (PARTICLE_WORK(particle, ParticleWorkChain)->segments_left == 0) {
        if (particle->timer < 30) {
            fade = (f32)(particle->timer - 1) / (f32)particle->timer;
            particle->color[0] *= fade;
            particle->color[1] *= fade;
            particle->color[2] *= fade;
        }
    }
}

void Particle_PickChainTurn(Particle *particle, f32 *angles) {
    f32 turn;

    angles[0] = PARTICLE_WORK(particle, ParticleWorkChain)->pitch +
                ((PARTICLE_WORK(particle, ParticleWorkChain)->spread * 0.5f) -
                        (PARTICLE_WORK(particle, ParticleWorkChain)->spread *
                                ((f32)(rand() & 0xFFFF) * 0.000015258789f)));
    angles[0] -= (angles[0] > PI) ? TWO_PI : ((angles[0] < -PI) ? -TWO_PI : 0.0f);
    turn = fabs((f64)(angles[0] - PARTICLE_WORK(particle, ParticleWorkChain)->prev_pitch));
    if (PARTICLE_WORK(particle, ParticleWorkChain)->turn_min < turn &&
            turn < PARTICLE_WORK(particle, ParticleWorkChain)->turn_max) {
        angles[0] = (angles[0] + PARTICLE_WORK(particle, ParticleWorkChain)->prev_pitch) * 0.5f;
    }

    angles[1] = particle->rot[1] + ((PARTICLE_WORK(particle, ParticleWorkChain)->spread * 0.5f) -
                                           (PARTICLE_WORK(particle, ParticleWorkChain)->spread *
                                                   ((f32)(rand() & 0xFFFF) * 0.000015258789f)));
    angles[1] -= (angles[1] > PI) ? TWO_PI : ((angles[1] < -PI) ? -TWO_PI : 0.0f);
    turn = fabs((f64)(angles[1] - PARTICLE_WORK(particle, ParticleWorkChain)->prev_yaw));
    if (PARTICLE_WORK(particle, ParticleWorkChain)->turn_min < turn &&
            turn < PARTICLE_WORK(particle, ParticleWorkChain)->turn_max) {
        angles[1] = (angles[1] + PARTICLE_WORK(particle, ParticleWorkChain)->prev_yaw) * 0.5f;
    }
}
