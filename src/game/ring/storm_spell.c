#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"

void StormSpell_Charge(Spell *spell) {
    ring_cast_e_emit_ring_wave(spell, 0xB4 - spell->timer);
    Spell_EmitWaveRing(spell, 0xB4 - spell->timer, 1.0f);
    Spell_EmitWaveSpark(spell, 0xB4 - spell->timer);
    if (spell->timer == 0xB4) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x210, 0x3C006C, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->state = 1;
        spell->timer = 0x141;
        spell->active_flag = 0;
    }
}

INCLUDE_ASM(func_00193C10);

void StormSpell_FadeOut(Spell *spell) {
    Vec4 color = D_00355D90;
    f32 fade;

    if (spell->timer == 0x28) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    if (spell->timer > 0x28) {
        Spell_EmitWaveRing(
                spell, (0x50 - spell->timer) * 15 + 0xB4, (f32)(spell->timer - 0x28) / 40.0f);
    }

    if (spell->timer >= 0x3C) {
        fade = (f32)(0x50 - spell->timer) / 20.0f;
    } else if (spell->timer < 0x1A) {
        fade = (f32)spell->timer / 25.0f;
    } else {
        fade = 1.0f;
    }

    effect_w33_c_spawn_camera_flash(
            color.vec, fade * player_w33_d_calc_cam_dist_atten(spell, 3072.0f));
}
