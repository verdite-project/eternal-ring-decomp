#include "common.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void OrbSpell_EmitBeam(f32 *from, f32 *to) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 dist;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    dist = Vec_Distance3D(from, to);
    effect_particle_extra.unk_00 = dist;
    if (!(dist < 50.0f)) {
        effect_particle_extra.unk_04 = to[0];
        effect_particle_extra.unk_08 = to[1];
        effect_particle_extra.unk_0C = to[2];
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x64;
        effect_particle_params.unk_18 = 0;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BITS(&effect_particle_params)->top = 0;
        scale.vec[1] = 0.35f;
        scale.vec[0] = 0.35f;
        scale.vec[2] = 0.2f;
        menu_spell_get_palette_color(color.vec, 5, 1.0f);
        Particle_Spawn(0xB, 0x2B, from, rot, scale.vec, color.vec);
    }
}
