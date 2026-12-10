#include "common.h"
#include "particle.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/string.h"
#include "include_asm.h"

void func_00125D00(void) {
    f32 pos[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = D_00354390;
    color = D_003543A0;
    effect_particle_params.life = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0x02000000;
    pos[0] = 1195.0f;
    pos[1] = -500.0f;
    pos[2] = 1882.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 3382.0f;
    pos[1] = -150.0f;
    pos[2] = 1700.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 4200.0f;
    pos[1] = -450.0f;
    pos[2] = 5318.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 9007.0f;
    pos[1] = -450.0f;
    pos[2] = 9011.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
}

INCLUDE_ASM(func_00125EA0);

void func_00125F18(void) {
    f32 pos[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = D_00354390;
    color = D_003543A0;
    effect_particle_params.life = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0x02000000;
    pos[0] = 5500.0f;
    pos[1] = -850.0f;
    pos[2] = 5250.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 1900.0f;
    pos[1] = -950.0f;
    pos[2] = 1550.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 5900.0f;
    pos[1] = -550.0f;
    pos[2] = 1450.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -2400.0f;
    pos[1] = -950.0f;
    pos[2] = 1750.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -5500.0f;
    pos[1] = -550.0f;
    pos[2] = 750.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = -4200.0f;
    pos[1] = -550.0f;
    pos[2] = -5450.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 5600.0f;
    pos[1] = -350.0f;
    pos[2] = -4650.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
    pos[0] = 400.0f;
    pos[1] = -650.0f;
    pos[2] = -6250.0f;
    Particle_Spawn(0x1B, 0xE, pos, vel, &scale, &color);
}
