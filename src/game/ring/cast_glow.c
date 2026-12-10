#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void CastGlow_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    /* retail sets up this vector and never uses it */
    (void)pos;
    if (spell->timer >= 0x10 && (spell->timer & 3) == 0) {
        effect_particle_params.life = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 5;
        scale.vec[0] = 2.0f;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[1] = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, spell->max_timer, 0.75f);
        menu_spell_get_palette_color(color.vec, spell->max_timer, 0.0f);
        color.vec[3] = 128.0f;
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        Particle_Spawn(0x17, 0x10, spell->pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x14) {
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 5;
        effect_particle_extra.color[2] = effect_particle_extra.color[1] =
                effect_particle_extra.color[0] = 64.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        scale.vec[1] = 2.0f;
        scale.vec[0] = 0.0f;
        color.vec[2] = color.vec[1] = color.vec[0] = 32.0f;
        color.vec[3] = 128.0f;
        Particle_Spawn(0x17, 0x10, spell->pos, rot, scale.vec, color.vec);
    }
}
