#include "common.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_0019D380(f32 *pos, f32 *rot, f32 *scale, f32 alpha) {
    sceVu0FVECTOR inner = { scale[0], scale[0], scale[0], 1.0f };
    sceVu0FVECTOR outer = { scale[1], scale[1], scale[1], 1.0f };
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, alpha };

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    rot[2] = PI - (f32)(game_frame_counter & 7) * 0.125 * TWO_PI;
    menu_spell_get_palette_color(color, 8, 1.0f);
    Particle_Spawn(0xD, 9, pos, rot, outer, color);
    effect_particle_params.fade = 0;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    rot[2] = PI - (f32)(game_frame_counter & 7) * 0.125 * TWO_PI;
    Vector_Scale(inner, inner, 0.25f);
    Particle_Spawn(0x8B, 0xA, pos, rot, inner, color);
}
