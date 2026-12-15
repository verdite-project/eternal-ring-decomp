#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/sound.h"
#include "game/ring.h"

void DropSpell_Lift(Spell *spell) {
    Vec4 color;
    s32 hit;
    f32 fade;

    color = effect_color_128_vec4;
    if (spell->timer == 316) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x217, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 16) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    if (spell->timer > 16) {
        map_spell_drop_offset_target(spell,
                (sinf((f32)(spell->timer - 16) / 300.0f * (2 * PI) - PI / 2) + 1.0f) * 384.0f);
        ring_cast_h_spawn_glow_a(spell, 1.0f);
    }

    if (spell->timer == 48) {
        sound_ops_a_play_se_3d(0x212, 0x42005C, spell->pos, 2560.0f);
    }

    if (spell->timer < 32) {
        fade = (f32)(32 - spell->timer);
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, fade * 0.03125f);
    }

    if (spell->timer < 16) {
        DropSpell_SpawnShards(spell);
        func_001A37C0(spell);
    }

    if (spell->timer == 16) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit = Spell_CheckHits(spell, 4, 3.0f);
        if (hit != 0 && (hit & 0x201)) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 1) {
        spell->timer = 65;
        spell->state = 2;
    }
}
