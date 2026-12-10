#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void ImpactBurst_Update(Spell *spell) {
    f32 pos[4];
    f32 ray_end[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 angle;
    f32 dist;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(ray_end, 0, sizeof(ray_end));
    ray_end[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (game_frame_counter % 6 == 0) {
        sound_ops_a_play_se_3d(0x20A, ((0x6E - spell->timer) << 16) | 0x40, spell->pos, 2560.0f);
    }

    if (spell->timer != 0x3C) {
        return;
    }

    effect_particle_params.life = 0xA;
    effect_particle_params.fade = 6;
    scale.vec[1] = 10.0f;
    i = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_10 = effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
            effect_particle_extra.unk_0C = 0.0f;
    scale.vec[0] = 0.0f;
    Vector_Copy(pos, spell->pos);
    rot[2] = 0.0f;
    rot[0] = HALF_PI;
    rot[1] = 0.0f;
    pos[1] -= 16.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 7, 1.0f);
    menu_spell_get_palette_color(color.vec, 7, 0.0f);
    Particle_Spawn(0x22, 0x12, pos, rot, scale.vec, color.vec);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 4.0f;
    rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    Particle_Spawn(0x1E, 0x12, pos, rot, scale.vec, color.vec);
    angle = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    do {
        angle += PI / 4;
        angle -= (PI < angle) ? TWO_PI : 0.0f;
        ray_end[0] = pos[0] - sinf(angle) * 250.0f;
        ray_end[1] = pos[1];
        ray_end[2] = pos[2] - cosf(angle) * 250.0f;
        dist = Vec_Distance3D(pos, ray_end);
        effect_particle_extra.unk_00 = dist;
        if (dist < 50.0f) {
            break;
        }

        effect_particle_extra.unk_04 = ray_end[0];
        effect_particle_extra.unk_08 = ray_end[1];
        effect_particle_extra.unk_0C = ray_end[2];
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 4;
        i++;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 3;
        effect_particle_params.unk_14 = 0x5A;
        scale.vec[2] = 0.5f;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_18 = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) = 0;
        scale.vec[0] = scale.vec[1] = 1.0f;
        menu_spell_get_palette_color(color.vec, 7, 1.0f);
        Particle_Spawn(0xB, 0x2B, pos, spell->rot, scale.vec, color.vec);
    } while (i < 8);
}
