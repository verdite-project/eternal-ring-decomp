#include "common.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/math.h"
#include "particle.h"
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

void StormSpell_Strike(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    Particle *effect;
    f32 *spell_pos;
    f32 yaw;
    f32 dist;
    s32 yaw_idx;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355D80;
    color = effect_color_128_vec4;
    ring_cast_e_emit_ring_wave(spell, 0xB4);
    Spell_EmitWaveRing(spell, 0xB4, 1.0f);
    Spell_EmitWaveSpark(spell, 0xB4);
    effect = SPELL_WORK(spell, SpellWorkMove)->effect;
    if (effect != NULL && (effect->model->render_flags & 1)) {
        ModelAnim_StepActiveClip(effect->model);
    }

    if (spell->timer == 1) {
        spell->timer = 0x50;
        spell->state = 2;
        spell->active_flag = 0;
    } else if (spell->timer % 15 == 0) {
        spell_pos = spell->pos;
        yaw = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        yaw_idx = (s32)(yaw * 4096.0f / TWO_PI) & 0xFFF;
        dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 250.0f + 50.0f;
        effect_particle_params.life = 0x78;
        effect_particle_extra.unk_00 = 25.0f;
        PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 0x10;
        effect_particle_params.fade = 15;
        effect_particle_extra.unk_04 = 1.0f;
        effect_particle_extra.unk_08 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.75f);
        menu_spell_get_palette_color(color.vec, 4, 0.75f);
        rot[0] = HALF_PI;
        rot[1] = yaw;
        rot[2] = 0.0f;
        Vector_Copy(pos, spell_pos);
        pos[0] += dist * sin_cos_table[yaw_idx];
        pos[2] += dist * sin_cos_table[yaw_idx + 0x400];
        SPELL_WORK(spell, SpellWorkMove)->effect =
                Particle_Spawn(0x77, 0x15, pos, rot, &scale, &color);
        sound_ops_a_play_se_3d(0x211, 0x48006C, spell_pos, 2560.0f);
        player_w33_d_emit_ring_burst(pos);
        player_w33_d_noop(pos);
        Spell_EmitFloorSplash(pos);
        Vector_Copy(effect_last_spawn_pos, spell_pos);
        hit = Spell_CheckHits(spell, 4, 1.0f / 7.0f);
        if (hit != 0 && (hit & 0x201)) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell_pos, 2560.0f);
        }

        menu_spell_clear_extra(spell);
    }
}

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
