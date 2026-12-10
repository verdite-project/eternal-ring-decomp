#include "common.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/enemy.h"
#include "game/math.h"
#include "sdk/string.h"

void func_0012A1A0(s32 power, f32 *pos, f32 *target) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 dist;
    f32 t;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00354390;
    color = D_003543A0;
    dist = Vec_Distance3D(pos, target);
    effect_particle_extra.unk_00 = dist;
    if (!(dist < 30.0f)) {
        if (power > 450) {
            power = 450;
        }

        t = (f32)(power - 300) / 150.0f;
        effect_particle_extra.unk_04 = target[0];
        effect_particle_extra.unk_08 = target[1];
        effect_particle_extra.unk_0C = target[2];
        effect_particle_params.life = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 100;
        effect_particle_params.unk_18 = effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BITS(&effect_particle_params)->top = 0;
        scale.vec[1] = 0.25f;
        scale.vec[0] = 0.25f;
        scale.vec[2] = 0.125f;
        color.vec[0] = t * 96.0f;
        color.vec[1] = t * 96.0f;
        color.vec[2] = t * 192.0f;
        Particle_Spawn(0xB, 0x2B, pos, rot, scale.vec, color.vec);
    }
}
