/* Ring spell cast charge ring effect helper. */
#include "common.h"
#include "ring/ring_cast_b.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

void ring_cast_b_emit_charge_ring(Spell *spell) {
    Vec4 scale;
    Vec4 color;
    u32 timer;
    f32 factor;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    timer = spell->timer;
    factor = 1.0f;
    if (timer < 0x3CU) {
        factor = (f32)timer / 60.0f;
    }

    Vector_Scale(scale.vec, scale.vec, factor);
    Particle_Spawn(0xC, 9, spell->pos, spell->rot, scale.vec, color.vec);
}
