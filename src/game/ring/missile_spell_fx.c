#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001A66D8(Spell *spell) {
    f32 rot[4];
    f32 spin[4];
    Vec4 base;
    Vec4 scale;
    f32 color[4];
    f32 strength;

    strength = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(spin, 0, sizeof(spin));
    spin[3] = 1.0f;
    base = effect_scale_one_vec4;
    scale = effect_scale_one_vec4;
    Vector_Copy(color, D_0034BFB0);
    if (spell->timer < 60) {
        strength = (f32)spell->timer / 60.0f;
    }

    spin[0] = PI - (f32)(game_frame_counter & 0x7F) * (2 * PI) * (1.0f / 128.0f);
    spin[1] = PI - (f32)(game_frame_counter % 160) * (2 * PI) / 160.0f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Copy(rot, spin);
    Vector_Scale(scale.vec, base.vec,
            sin_cos_table[(game_frame_counter * 12) & 0xFFF] * 0.2f * strength + strength);
    Particle_Spawn(0x17, 0xA, spell->pos, rot, scale.vec, color);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = PI / 2;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    Vector_Add(rot, rot, spin);
    rot[0] -= (rot[0] > PI) ? 2 * PI : ((rot[0] < -PI) ? -2 * PI : 0.0f);
    Vector_Scale(scale.vec, base.vec,
            sin_cos_table[(game_frame_counter * 6) & 0xFFF] * 0.2f * strength + strength);
    Particle_Spawn(0x17, 0xA, spell->pos, rot, scale.vec, color);
    effect_particle_params.life = 1;
    rot[1] = PI / 2;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    Vector_Add(rot, rot, spin);
    rot[0] -= (rot[0] > PI) ? 2 * PI : ((rot[0] < -PI) ? -2 * PI : 0.0f);
    Vector_Scale(scale.vec, base.vec,
            sin_cos_table[(game_frame_counter * 8) & 0xFFF] * 0.2f * strength + strength);
    Particle_Spawn(0x17, 0xA, spell->pos, rot, scale.vec, color);
}
