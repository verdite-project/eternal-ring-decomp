#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "include_asm.h"

INCLUDE_ASM(func_001AA548);
INCLUDE_ASM(func_001AA8E0);
INCLUDE_ASM(func_001AAE40);

void RingSeal_EmitSideGlows(Spell *spell, s32 timer) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 fade;

    fade = 1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    if (spell->timer < 0x3D) {
        fade = (f32)timer / 60.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = PI * 0.75f;
    rot[1] = spell->rot[1] + HALF_PI;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    rot[2] = 0.0f;
    Vector_Copy(pos, spell->pos);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.5f;
    pos[1] += 32.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Vector_Scale(color.vec, color.vec, fade);
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
    rot[1] = spell->rot[1] - HALF_PI;
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    Vector_Copy(pos, spell->pos);
    pos[1] += 32.0f;
    Particle_Spawn(0x76, 0xA, pos, rot, scale.vec, color.vec);
}
