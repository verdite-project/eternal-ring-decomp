#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/core.h"
#include "game/sound.h"

void CrawlSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    /* The frame counter stays fixed during this update, including the eighth-frame pass. */
    f32 size;
    s32 life;
    f32 zero;
    s32 angle;
    s32 ground;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    effect_w33_c_find_spell_target(spell);
    if (!(spell->timer & 0x1F)) {
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 600) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    ground = CrawlSpell_Move(spell);
    SPELL_WORK(spell, SpellWorkSlot)->unk_24 = ground;
    if (ground == -1) {
        spell->timer = 1;
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);

        return;
    }

    if (spell->timer >= 121 && spell->timer < 570) {
        Spell_CheckHits(spell, 4, 1.0f);
    }

    if (!(game_frame_counter & 3)) {
        if (spell->timer < 240) {
            life = (spell->timer >> 1) + 1;
        } else {
            life = 120;
        }

        angle = (game_frame_counter & 0x7F) * 32;
        size = (f32)life / 10.0f + 1.0f;
        effect_particle_params.unk_14 = 6000;
        effect_particle_params.life = life;
        effect_particle_params.unk_08 = 0;
        /* The first spiral resets the full control word after setting delay and mode. */
        Particle_SetSpiralScaleInline(0, 0);
        effect_particle_params.unk_10 = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = scale.vec[0] * 0.5f * 20.0f;
        effect_particle_extra.unk_04 = spell->pos[0] - sin_cos_table[angle] * 64.0f;
        effect_particle_extra.unk_08 = spell->pos[2] - sin_cos_table[angle + 0x400] * 64.0f;
        effect_particle_extra.unk_0C = PI / 12.0f;
        effect_particle_extra.unk_10 = -8.0f;
        effect_particle_extra.color[0] = -0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        Particle_Spawn(0x39, 0x2A, spell->pos, rot, &scale, &color);
        effect_particle_params.ctrl = 0;
        Particle_SetSpiralScaleInline(1, 30);
        effect_particle_params.life = life;
        effect_particle_extra.unk_00 = 24.0f;
        effect_particle_extra.unk_04 = spell->pos[0] - sin_cos_table[angle] * 64.0f;
        effect_particle_extra.unk_08 = spell->pos[2] - sin_cos_table[angle + 0x400] * 64.0f;
        effect_particle_extra.unk_0C = PI / 12.0f;
        effect_particle_extra.unk_10 = -8.0f;
        effect_particle_extra.color[0] = -0.0f;
        effect_particle_extra.color[1] = 2.0f;
        effect_particle_extra.color[2] = 0.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.0f;
        effect_particle_params.unk_08 = 0;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(color.vec, 2, 1.0f);
        Particle_Spawn(0x58, 0x29, spell->pos, rot, &scale, &color);
    }

    if (SPELL_WORK(spell, SpellWorkSlot)->unk_24 != 0) {
        angle = (game_frame_counter & 0x7F) * 32;
        if (!(game_frame_counter & 7)) {
            zero = 0.0f;
            effect_particle_params.life = 24;
            effect_particle_params.fade = 20;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_0C = zero;
            effect_particle_extra.unk_08 = zero;
            effect_particle_extra.unk_04 = zero;
            effect_particle_extra.color[2] = 96.0f;
            effect_particle_extra.color[1] = 96.0f;
            effect_particle_extra.color[0] = 96.0f;
            rot[0] = zero;
            rot[1] = zero;
            rot[2] = zero;
            scale.vec[0] = 1.0f;
            scale.vec[1] = size;
            color.vec[2] = 96.0f;
            color.vec[1] = 96.0f;
            color.vec[0] = 96.0f;
            Vector_Copy(pos, spell->pos);
            pos[0] = spell->pos[0] - sin_cos_table[angle] * 64.0f;
            pos[1] -= 5.0f;
            pos[2] = spell->pos[2] - sin_cos_table[angle + 0x400] * 64.0f;
            Particle_Spawn(0x29, 0x12, pos, rot, &scale, &color);
        }

        effect_particle_params.life = 30;
        effect_particle_params.unk_08 = spell->pos[1];
        effect_particle_extra.unk_00 = 10.0f;
        effect_particle_params.fade = 15;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = -0.33333334f;
        effect_particle_extra.unk_10 = 25.0f;
        effect_particle_extra.color[0] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        effect_particle_extra.color[2] = 80.0f;
        color.vec[0] = 96.0f;
        color.vec[1] = 96.0f;
        color.vec[2] = 80.0f;
        scale.vec[1] = 4.0f;
        scale.vec[0] = 0.0f;
        rot[0] = 0.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        rot[2] = 0.0f;
        pos[1] = spell->pos[1];
        pos[0] = spell->pos[0] - sin_cos_table[angle] * 64.0f;
        pos[2] = spell->pos[2] - sin_cos_table[angle + 0x400] * 64.0f;
        Particle_Spawn(0xC, 0x2C, pos, rot, &scale, &color);
    }
}

s32 CrawlSpell_Move(Spell *spell) {
    f32 pos[4];
    f32 floor_y;
    f32 drop;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 floor_result;
    s32 grounded = 0;

    pitch_idx = (s32)(spell->rot[0] * 4096.0f / TWO_PI) & 0xFFF;
    yaw_idx = (s32)(spell->rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    Vector_Copy(pos, spell->pos);
    if (SPELL_WORK(spell, SpellWorkSlot)->unk_24 == 1) {
        pos[1] -= 150.0f;
    }

    floor_result = effect_w29_b_check_floor(pos, &floor_y);
    spell->pos[0] -= spell->meta->speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    if (SPELL_WORK(spell, SpellWorkSlot)->unk_24 != 1) {
        spell->pos[1] -= spell->meta->speed * sin_cos_table[pitch_idx];
    }

    spell->pos[2] -=
            spell->meta->speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    if (spell->pos[1] >= floor_y && floor_result == 0) {
        spell->pos[1] = floor_y;

        return 1;
    }

    if (floor_result != 0 && spell->pos[1] >= 5120.0f) {
        return -1;
    } else if (floor_result == 0) {
        return grounded;
    } else {
        drop = floor_y - spell->pos[1];
        if (drop >= 0.0f && drop <= 50.0f) {
            grounded = 1;
        } else {
            return 0;
        }
    }

    return grounded;
}
