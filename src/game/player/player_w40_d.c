/* Player spell beam hit particle emitter (0x001A26E8 - 0x001A281F). */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/math.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void player_w40_d_emit_beam_hit(Spell *spell, f32 *pos, f32 *target_pos) {
    Vec4 scale;
    Vec4 color;
    f32 dist;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    dist = Vec_Distance3D(pos, target_pos);
    effect_particle_extra.unk_00 = dist;
    if (!(dist < 50.0f)) {
        effect_particle_extra.unk_04 = target_pos[0];
        effect_particle_extra.unk_08 = target_pos[1];
        effect_particle_extra.unk_0C = target_pos[2];
        effect_particle_params.life = 2;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x5F;
        effect_particle_params.unk_18 = 0;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) = 0;
        scale.vec[1] = 0.5f;
        scale.vec[0] = 0.5f;
        scale.vec[2] = 0.375f;
        menu_spell_get_palette_color(color.vec, 2, 2.0f);
        Particle_Spawn(0xB, 0x2B, pos, spell->rot, scale.vec, color.vec);
    }
}
