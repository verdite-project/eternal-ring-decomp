/* The snare spell's strike state. */
#include "common.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void SnareSpell_Strike(Spell *spell) {
    f32 pos[4];
    Vec4 color;
    f32 alpha;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    color = D_00355EC0;
    if (spell->timer == 0xB4) {
        ring_cast_c_calc_front_pos(spell, pos);
        func_001A53E8(pos);
        ring_spell_snare_hide_actor(spell);
        sound_ops_a_play_se_3d(0x212, 0x36007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x1FF, 0x44007F, spell->pos, 2560.0f);
    }

    if (spell->timer == 0x69) {
        func_001A4EA0(spell);
        func_001A58B0(spell->pos);
        sound_ops_a_play_se_3d(0x1FF, 0x3C007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x216, 0x360070, spell->pos, 2560.0f);
    }

    if (spell->timer >= 0x5AU) {
        ring_spell_snare_show_actor(spell);
        ring_cast_c_spawn_charge_orb(spell, 1.0f);
    }

    if (spell->timer - 0x59 < 0x10U) {
        alpha = (f32)(0x69 - spell->timer) * 0.0625f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    } else if (spell->timer - 0x23 < 0x36U) {
        alpha = (f32)(spell->timer - 0x23) * 0.015625f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer == 0x69) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit = Spell_CheckHits(spell, 4, 3.0f);
        if (hit != 0 && (hit & 0x201)) {
            sound_ops_a_play_se_3d(0x216, 0x340070, spell->pos, 2560.0f);
        }
    }
}
