#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/map.h"
#include "game/ring.h"
#include "game/sound.h"

void PillarSpell_Rise(Spell *spell) {
    f32 fall;
    f32 rise;
    f32 pulse;

    if (spell->timer == 180) {
        sound_ops_a_play_se_3d(0x206, 0x3C0060, spell->pos, 2560.0f);
    }

    if (spell->timer >= 120) {
        fall = (f32)(180 - spell->timer) / 60.0f;
        rise = (f32)(spell->timer - 120) / 60.0f;
        func_001A3490(spell, fall, rise);
        pulse = (1.0 - rise) * 0.5;
        ring_cast_d_spawn_aura_pulse(spell, pulse);
    } else if (spell->timer >= 60 && spell->timer < 120) {
        ring_cast_d_spawn_aura_pulse(spell, 0.5f);
    } else if (spell->timer < 60) {
        ring_cast_d_spawn_aura_pulse(spell, ((f32)(60 - spell->timer) / 60.0f + 1.0) * 0.5);
    }

    if (spell->timer == 1) {
        spell->state = spell->timer;
        spell->timer = 181;
        func_001A3608(spell);
        map_spell_pillar_hide_target(spell);
        map_spell_pillar_sync_target(spell);
        sound_ops_a_play_se_3d(0x1F4, 0x2B007F, spell->pos, 2560.0f);
    }
}

void PillarSpell_Swirl(Spell *spell) {
    map_spell_pillar_sync_target(spell);
    ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    if (spell->timer == 0xA5) {
        ring_cast_d_spawn_pillar_burst(spell);
    }

    if (spell->timer >= 0x64 && spell->timer < 0xA5) {
        ring_cast_d_spawn_swirl_particle(spell, (f32)(0xA5 - spell->timer) / 65.0f * 512.0f);
    }

    if (spell->timer == 0x3C) {
        sound_ops_a_play_se_3d(0x212, 0x37006C, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->timer = 0x25;
        spell->state = 2;
    }
}

void PillarSpell_Burst(Spell *spell) {
    Vec4 color = effect_color_128_vec4;

    /* retail sets up this spawn colour and never uses it */
    (void)color;
    map_spell_pillar_sync_target(spell);
    ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    if ((spell->timer & 3) == 0) {
        PillarSpell_SpawnBeam(spell, (0x24 - spell->timer) * 64 + 2048);
        PillarSpell_SpawnBeam(spell, (spell->timer - 4) * 64);
    }

    if (spell->timer == 4) {
        PillarSpell_SpawnBurst(spell);
        sound_ops_a_play_se_3d(0x202, 0x3C007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x204, 0x300060, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->timer = 0x81;
        spell->state = 3;
    }
}

void PillarSpell_Strike(Spell *spell) {
    Vec4 color;
    f32 fade;
    f32 alpha;
    s32 hit;

    color = effect_color_128_vec4;
    if (spell->timer > 64) {
        map_spell_pillar_sync_target(spell);
    }

    if (spell->timer >= 96) {
        ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    }

    if (spell->timer >= 65 && spell->timer < 97) {
        fade = (f32)(96 - spell->timer);
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, fade * 0.03125f);
        ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    } else if (spell->timer < 65) {
        alpha = (f32)spell->timer * 0.015625f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
        ring_cast_d_spawn_aura_pulse(spell, alpha);
    }

    if (spell->timer == 64) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit = Spell_CheckHits(spell, 4, 3.0f);
        if (hit != 0 && (hit & 0x201)) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
    }
}
