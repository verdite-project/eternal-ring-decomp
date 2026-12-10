#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void Spell_EmitChargeFlashes(Spell *spell, f32 *pos, f32 *rot) {
    Vec4 scale;
    Vec4 color;

    scale = D_00356020;
    color = D_00356030;
    if (spell->timer == 0x46) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x19;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        scale.vec[0] = 0.15f;
        scale.vec[1] = 0.6f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Particle_Spawn(0x19, 0x12, pos, rot, scale.vec, color.vec);
        effect_particle_params.life = 0x2D;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 64.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 0.0f;
        Particle_Spawn(0x17, 0x12, pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x41) {
        effect_particle_params.life = 0x28;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 48.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 0.0f;
        Particle_Spawn(0x17, 0x12, pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x2D) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.10471976f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        scale.vec[0] = 0.15f;
        scale.vec[1] = 1.5f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Particle_Spawn(0x21, 0x10, pos, rot, scale.vec, color.vec);
    }
}
