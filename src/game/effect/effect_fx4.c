/* Arc lightning effect update (0x001621E0 - 0x0016249B). */
#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

void effect_fx_arc_update(Particle *particle) {
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    Vec4 base_color;
    u32 timer;
    f32 intensity;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 radius;
    f32 horiz;
    s32 effect_id;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    timer = particle->timer;
    rot[3] = 1.0f;
    if ((s32)(timer - 4) != PARTICLE_WORK(particle, ParticleWorkArcBolt)->spawn_at) {
        if (timer < 5U) {
            if (timer >= 4U) {
                intensity = 0.0f;
            } else {
                intensity = ((f32)timer / 3.0f) * 0.5f;
            }

            menu_spell_get_palette_color(particle->color,
                    PARTICLE_WORK(particle, ParticleWorkArcBolt)->mode >> 4, intensity);
        }
    } else {
        Vector_Copy(rot, particle->rot);
        rot[0] = PARTICLE_WORK(particle, ParticleWorkArcBolt)->base_pitch;
        pitch_idx = (s32)((rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
        yaw_idx = (s32)((rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(pos, particle->pos);
        radius = particle->scale[2] * 15.0f;
        horiz = radius * sin_cos_table[pitch_idx + 0x400];
        pos[0] -= horiz * sin_cos_table[yaw_idx];
        pos[1] -= radius * sin_cos_table[pitch_idx];
        pos[2] -= horiz * sin_cos_table[yaw_idx + 0x400];
        if (Particle_SteerArcBolt(particle, pos, rot) == 0) {
            memset(scale, 0, sizeof(scale));
            scale[3] = 1.0f;
            base_color = D_00354DA0;
            item_w44_c_copy_block64(&particle->duration, &effect_particle_params);
            Vector_Copy(scale, particle->scale);
            if (scale[2] < 0.25f) {
                scale[2] = 0.25f;
            }

            effect_id = D_003306F8[3][rand() % 4];
            Particle_Spawn(effect_id, 0x3A, pos, rot, scale, particle->color);
        }
    }
}
