#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/map_object.h"
#include "game/math.h"

void Particle_UpdateArcBolt(Particle *particle) {
    ParticleWorkArcBolt *arc;
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    /* set up and never read, as in retail */
    Vec4 color;
    s32 branched;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 kind;
    f32 length;
    f32 reach;
    f32 depth;

    arc = PARTICLE_WORK(particle, ParticleWorkArcBolt);
    branched = 0;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    if (arc->mode != 0) {
        mapobj_act_a_spawn_burst(particle);
    }

    if (particle->timer != (u32)arc->spawn_at) {
        return;
    }

again:
    Vector_Copy(rot, particle->rot);
    rot[0] = arc->base_pitch;
    pitch_idx = (s32)((rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    Vector_Copy(pos, particle->pos);
    length = particle->scale[2] * 49.0f;
    reach = length * sin_cos_table[pitch_idx + 0x400];
    pos[0] -= reach * sin_cos_table[yaw_idx];
    pos[1] -= length * sin_cos_table[pitch_idx];
    pos[2] -= reach * sin_cos_table[yaw_idx + 0x400];
    if (mapobj_act_a_steer_toward(particle, pos, rot) != 0) {
        return;
    }

    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    color = D_00354DA0;
    item_w44_c_copy_block64(&particle->duration, &effect_particle_params);
    kind = D_003306F8[arc->row][rand() % 4];
    Vector_Copy(scale, particle->scale);
    if (branched) {
        mapobj_act_a_offset_orbit_pos(particle, &effect_particle_extra);
        scale[0] *= 0.5f;
        scale[1] *= 0.5f;
        depth = scale[2];
        if (0.25f < depth) {
            depth *= 0.75f;
        }

        scale[2] = depth;
    }

    Particle_Spawn(kind, 0x2B, pos, rot, scale, particle->color);
    if (!branched) {
        if ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) > (f32)arc->branch_chance / 100.0f) {
            branched = 1;
            goto again;
        }
    }

    arc->mode &= 0xF0;
    (void)color;
}
