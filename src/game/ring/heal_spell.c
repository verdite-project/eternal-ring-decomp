#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/libdev.h"
#include "game/ring.h"

void HealSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    /* retail sets up these spawn vectors and never uses them */
    (void)scale;
    if (spell->timer >= 0x2C && spell->timer <= 0x3C) {
        alpha = (f32)(0x3C - spell->timer) * 0.0625f;
        color.vec[0] = color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer < 0x2C) {
        alpha = (f32)spell->timer / 44.0f;
        color.vec[0] = color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer == 0x3C) {
        player_add_hp(
                func_001BBC00(game_work_state.unk_20, SPELL_AS(spell, SpellElemPower)->elem_power) *
                32 / 10);
    }
}

INCLUDE_ASM(func_001925D8);
