#include "common.h"
#include "particle.h"
#include "actor.h"
#include "game/core.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/string.h"

void func_001254F8(void) {
    f32 pos[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;
    ModelInstance *model;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = D_00354390;
    color = D_003543A0;
    for (i = 0; i < 4; i++) {
        model = &stage_model_slots[i + 22];
        model->flags |= 1;
        model->flags2 |= 4;
        core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0x2C0000);
    }

    effect_particle_params.life = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0x03000000;
    pos[0] = 911.0f;
    pos[1] = -420.0f;
    pos[2] = 2200.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -911.0f;
    pos[1] = -420.0f;
    pos[2] = 2200.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 911.0f;
    pos[1] = -420.0f;
    pos[2] = -2200.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -911.0f;
    pos[1] = -420.0f;
    pos[2] = -2200.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 2200.0f;
    pos[1] = -420.0f;
    pos[2] = 911.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -2200.0f;
    pos[1] = -420.0f;
    pos[2] = 911.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 2200.0f;
    pos[1] = -420.0f;
    pos[2] = -911.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -2200.0f;
    pos[1] = -420.0f;
    pos[2] = -911.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
}
