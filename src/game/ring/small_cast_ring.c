#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void SmallCastRing_Update(Spell *spell) {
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
    /* retail sets up these vectors and never uses them */
    (void)pos;
    (void)rot;
    if (spell->timer == 5) {
        effect_particle_params.life = 0x1C;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0xA;
        effect_particle_extra.unk_10 = 0.02617994f;
        menu_spell_get_palette_color(effect_particle_extra.color, spell->max_timer, 1.0f);
        scale.vec[0] = 0.5f;
        scale.vec[1] = 0.35f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Particle_Spawn(0x19, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 0xF;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 64.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 0.0f;
        Particle_Spawn(0x17, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
    }

    if (spell->timer == 1) {
        effect_particle_params.life = 0xF;
        effect_particle_params.fade = 5;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[2] = 96.0f;
        color.vec[2] = 128.0f;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[1] = 16.0f;
        effect_particle_extra.color[0] = 16.0f;
        color.vec[1] = 64.0f;
        color.vec[0] = 64.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 0.0f;
        Particle_Spawn(0x17, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
    }
}
