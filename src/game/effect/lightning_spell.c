#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void LightningSpell_Aim(Spell *spell) {
    Vec4 target;
    Vec4 scale;
    Vec4 color;
    f32 dist;
    s32 count;

    count = 0;
    target = effect_scale_one_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    do {
        spell->target = func_0017C500(&dist);
        sound_ops_a_play_se_3d(0x1FC, 0x3C006C, spell->pos, 2560.0f);
        ring_cast_f_place_target_b(spell, target.vec, dist);
        effect_particle_extra.unk_00 = Vec_Distance3D(spell->pos, target.vec);
        if (effect_particle_extra.unk_00 < 30.0f) {
            return;
        }

        effect_particle_params.ctrl = 0;
        count++;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0x91;
        effect_particle_extra.unk_04 = target.vec[0];
        effect_particle_params.life = 1;
        effect_particle_extra.unk_08 = target.vec[1];
        effect_particle_extra.unk_0C = target.vec[2];
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x4B;
        effect_particle_params.unk_18 = 0;
        scale.vec[1] = 3.0f;
        scale.vec[0] = 3.0f;
        scale.vec[2] = 2.5f;
        menu_spell_get_palette_color(color.vec, 9, 1.0f);
        Particle_Spawn(0xB, 0x32, spell->pos, spell->rot, &scale, &color);
    } while (count <= 0);

    if (!(dist > 1024.0f)) {
        spell->state = 1;
        spell->timer = 2;
    }
}

INCLUDE_ASM(func_0018D500);
