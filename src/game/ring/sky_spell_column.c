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

void SkySpell_SpawnColumn(f32 *pos, s32 timer, f32 scale) {
    f32 at[4];
    f32 rot[4];
    Vec4 size;
    Vec4 color;
    f32 t;

    t = (f32)timer / 60.0f;
    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = D_00355DA0;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[0] = -PI;
    rot[2] = 0.0f;
    rot[1] = (f32)(game_frame_counter & 0xF) * (2 * PI) / 16.0f;
    size.vec[1] = t * 50.0f + 75.0f;
    size.vec[0] = size.vec[2] = t * 3.0f;
    menu_spell_get_palette_color(color.vec, 4, scale * 0.5f);
    Vector_Copy(at, pos);
    at[1] -= 600.0f;
    Particle_Spawn(0x88, 0xA, at, rot, size.vec, color.vec);
}
