/* Stage particle emitter setup helper. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include "sdk/string.h"
#include "game/gfx.h"
#include "game/enemy.h"

void gfx_spawn_stage_particles_c(void) {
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
    D_0024889C[0] = 0x10000000;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    Particle_Spawn(0x35, 0x11, pos, vel, &scale, &color);
}
