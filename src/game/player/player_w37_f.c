/* Player target-tracking spell burst update (0x001949B0 - 0x00194B33). */
#include "common.h"
#include "player/player_w37_f.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/effect.h"
#include "actor.h"
#include "game/player.h"

void player_w37_f_burst_update(Spell *spell) {
    f32 work_pos[4];
    f32 work_rot[4];
    Vec4 scale;
    Vec4 color;
    f32 scale_ratio;

    scale_ratio = (f32)(0x3C - spell->timer) / 60.0f;
    memset(work_pos, 0, sizeof(work_pos));
    work_pos[3] = 1.0f;
    memset(work_rot, 0, sizeof(work_rot));
    work_rot[3] = 1.0f;
    scale = D_00355DE0;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(color.vec, color.vec, scale_ratio);
    Particle_Spawn(0x74, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    if (spell->timer == 0x3C) {
        player_w35_b_emit_scatter_spark(spell);
        sound_ops_a_play_se_3d(0x206, 0x540050, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->state = spell->timer;
        spell->timer = 0x3D;
    }
}
