/* Player spell floor ring particle emitter (0x0019D1F0 - 0x0019D37F). */
#include "common.h"
#include "player/player_w37_h.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/player.h"
#include "game/effect.h"

void player_w37_h_emit_floor_ring(Spell *spell) {
    f32 ring_pos[4];
    f32 ring_rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;

    memset(ring_pos, 0, sizeof(ring_pos));
    ring_pos[3] = 1.0f;
    memset(ring_rot, 0, sizeof(ring_rot));
    ring_rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        Vector_Copy(ring_pos, spell->pos);
        ring_pos[1] = floor_y - 5.0f;
        ring_rot[0] = HALF_PI;
        ring_rot[1] = ring_rot[2] = 0.0f;
        ring_rot[3] = 1.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 3.0f;
        menu_spell_get_palette_color(color.vec, 4, (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f));
        effect_w46_e_scale_vectors_by_life(spell, scale.vec, color.vec, floor_y);
        Particle_Spawn(0x22, 0xA, ring_pos, ring_rot, scale.vec, color.vec);
    }
}
