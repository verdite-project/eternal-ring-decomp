#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"

void CureSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    /* retail sets up these spawn vectors and never uses them */
    (void)scale;
    (void)color;
    if (spell->timer == 0x6E) {
        func_00191F10();
    }

    if (spell->timer == 0x50) {
        func_00192088();
        sound_ops_a_play_se_simple(0x213, 0x3C006C);
        sound_ops_a_play_se_simple(0x214, 0x3C006C);
    }

    if (spell->timer < 0x50) {
        CureSpell_Flash(spell);
    }

    if (spell->timer == 0x3C) {
        game_work_state.unk_272[0] = 0;
    }
}

INCLUDE_ASM(func_00191F10);
INCLUDE_ASM(func_00192088);

void CureSpell_Flash(Spell *spell) {
    Vec4 color = D_00355D10;
    f32 alpha;

    if (spell->timer >= 0x40 && spell->timer <= 0x50) {
        alpha = (f32)(0x50 - spell->timer) * 0.0625f;
        color.vec[0] = 0.0f;
        color.vec[1] = 24.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer < 0x40) {
        alpha = (f32)spell->timer * 0.015625f;
        color.vec[0] = 0.0f;
        color.vec[1] = 24.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }
}
