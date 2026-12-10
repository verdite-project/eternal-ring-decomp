#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void BlastBoltSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    Spell *blast;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    if (spell->timer == 0xD2) {
        effect_particle_params.life = 3;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1770, 0x3C006C, spell->pos, 2560.0f);
    }

    if (spell->timer > 0xC8) {
        return;
    }

    if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    if (spell->timer < 2) {
        return;
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 1.0f) != 0) {
        blast = effect_w29_b_spawn_spell(0x22, spell->pos, spell->rot, spell->kind, spell->flags);
        spell->timer = 1;
        blast->meta = spell->meta;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);

        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    scale.vec[1] = 0.5f;
    scale.vec[0] = 0.5f;
    scale.vec[2] = 1.0f;
    menu_spell_get_palette_color(color.vec, 3, 1.25f);
    Particle_Spawn(0x1E, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x10;
    effect_particle_params.unk_0C = 999999;
    effect_particle_extra.unk_00 = 4.0f;
    effect_particle_extra.unk_10 = 0.06f;
    effect_particle_params.unk_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 4.0f;
    BlastBoltSpell_PickTrailPoint(spell, pos, rot);
    menu_spell_get_palette_color(color.vec, 3, 0.2f);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 2.0f;
    Particle_Spawn(0xA, 0x20, pos, rot, scale.vec, color.vec);
    if ((game_frame_counter & 3) == 0) {
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 3;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.18479957f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 32.0f;
        menu_spell_get_palette_color(color.vec, 3, 1.0f);
        scale.vec[0] = 0.5f;
        scale.vec[1] = 3.0f;
        Vector_Copy(rot, spell->rot);
        rot[2] = spell->timer % 7 / 7.0f * TWO_PI;
        Particle_Spawn(0x1E, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
    }
}

void BlastBoltSpell_PickTrailPoint(Spell *spell, f32 *pos, f32 *rot) {
    s32 angle_idx;
    s32 pitch_idx;
    s32 yaw_idx;

    angle_idx =
            (s32)((PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI) * 4096.0f / TWO_PI) & 0xFFF;
    rot[0] = -spell->rot[0] - sin_cos_table[angle_idx] * HALF_PI;
    rot[1] = (spell->rot[1] + PI) - sin_cos_table[angle_idx + 0x400] * HALF_PI;
    rot[0] -= (rot[0] > PI) ? TWO_PI : ((rot[0] < -PI) ? -TWO_PI : 0.0f);
    rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
    pitch_idx = (s32)(rot[0] * 4096.0f / TWO_PI) & 0xFFF;
    yaw_idx = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
    pos[0] = spell->pos[0] - sin_cos_table[pitch_idx + 0x400] * 32.0f * sin_cos_table[yaw_idx];
    pos[1] = spell->pos[1] - sin_cos_table[pitch_idx] * 32.0f;
    pos[2] = spell->pos[2] -
             sin_cos_table[pitch_idx + 0x400] * 32.0f * sin_cos_table[yaw_idx + 0x400];
}
