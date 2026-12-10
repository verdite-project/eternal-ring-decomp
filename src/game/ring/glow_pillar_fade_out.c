#include "common.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "sdk/string.h"

void func_0018C1F8(Spell *spell) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(rot, 0, sizeof(rot));
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    rot[1] = HALF_PI;
    if (spell->timer > 0x3C) {
        f32 bright = (0x4B - spell->timer) / 15.0f * 190.0f;

        bright += 64.0f;
        scale.vec[1] = 1.5f;
        color.vec[0] = color.vec[1] = color.vec[2] = bright;
    } else {
        f32 bright = spell->timer / 60.0f * 255.0f;

        scale.vec[1] = 1.5f;
        color.vec[0] = color.vec[1] = color.vec[2] = bright;
    }

    Particle_Spawn(0x2B, 0xA, spell->pos, rot, scale.vec, color.vec);
}
