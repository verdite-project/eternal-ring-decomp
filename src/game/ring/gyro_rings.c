#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_EmitGyroRings(Spell *spell) {
    f32 rot[4];
    f32 base[4];
    Vec4 unit_scale;
    Vec4 scale;
    f32 color[4];
    f32 fade;

    memset(rot, 0, sizeof(rot));
    fade = 1.0f;
    rot[3] = 1.0f;
    memset(base, 0, sizeof(base));
    base[3] = 1.0f;
    unit_scale = effect_scale_one_vec4;
    scale = effect_scale_one_vec4;
    Vector_Copy(color, D_0034BFD0);
    if (spell->timer < 60) {
        fade = (f32)spell->timer / 60.0f;
    }

    base[0] = PI - (f32)(game_frame_counter & 0x7F) * TWO_PI * 0.0078125f;
    base[1] = PI - (f32)(game_frame_counter % 160) * TWO_PI / 160.0f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Copy(rot, base);
    Vector_Scale(scale.vec, unit_scale.vec,
            sin_cos_table[(game_frame_counter * 12) & 0xFFF] * 0.2f * fade + fade);
    Particle_Spawn(0x17, 0xA, spell->pos, rot, scale.vec, color);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = HALF_PI;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    Vector_Add(rot, rot, base);
    rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
    Vector_Scale(scale.vec, unit_scale.vec,
            sin_cos_table[(game_frame_counter * 6) & 0xFFF] * 0.2f * fade + fade);
    Particle_Spawn(0x17, 0xA, spell->pos, rot, scale.vec, color);
    effect_particle_params.life = 1;
    rot[1] = HALF_PI;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    Vector_Add(rot, rot, base);
    rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
    Vector_Scale(scale.vec, unit_scale.vec,
            sin_cos_table[(game_frame_counter * 8) & 0xFFF] * 0.2f * fade + fade);
    Particle_Spawn(0x17, 0xA, spell->pos, rot, scale.vec, color);
}
