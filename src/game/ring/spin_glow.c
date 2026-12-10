#include "common.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001A8F58(f32 *dst, f32 *src, f32 *scale, f32 size) {
    sceVu0FVECTOR outer = { scale[0], scale[0], scale[0], 1.0f };
    sceVu0FVECTOR inner = { scale[1], scale[1], scale[1], 1.0f };
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, size };

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    src[2] = 3.1415927410125732421875 -
             (f32)(game_frame_counter & 7) * 0.125 * 6.283185482025146484375;
    menu_spell_get_palette_color(color, 5, 1.0f);
    Particle_Spawn(0xD, 9, dst, src, inner, color);
    effect_particle_params.ctrl = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    src[2] = 3.1415927410125732421875 -
             (f32)(game_frame_counter & 7) * 0.125 * 6.283185482025146484375;
    Vector_Scale(outer, outer, 0.25f);
    Particle_Spawn(0x8B, 0xA, dst, src, outer, color);
}
