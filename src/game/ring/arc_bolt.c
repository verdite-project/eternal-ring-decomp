#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void ArcBolt_Update(Spell *spell) {
    s32 i;
    s32 pitch;
    s32 yaw;
    f32 step;
    f32 width;
    f32 length;

    if (game_frame_counter % 6 == 0) {
        sound_ops_a_play_se_3d(0x20A, 0x4F0040, spell->pos, 2560.0f);
    }

    for (i = 0; i < spell->sub_timer; i++) {
        Vec4 scale;
        Vec4 color;

        scale = effect_scale_one_vec4;
        color = D_00355C60;
        effect_particle_params.life = spell->max_timer;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        color.vec[0] *= (f32)spell->timer / (f32)spell->max_timer;
        color.vec[1] *= (f32)spell->timer / (f32)spell->max_timer;
        color.vec[2] *= (f32)spell->timer / (f32)spell->max_timer;
        scale.vec[0] = scale.vec[1] = SPELL_WORK(spell, SpellWorkEmit)->thickness;
        scale.vec[2] = SPELL_WORK(spell, SpellWorkEmit)->seg_length;
        menu_spell_get_palette_color(color.vec, 7, 1.0f);
        Particle_Spawn(0xB, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        if (spell->state != 0) {
            Spell_EmitSparkle(spell);
        }

        pitch = (s32)(spell->rot[0] * 4096.0f / TWO_PI) & 0xFFF;
        yaw = (s32)(spell->rot[1] * 4096.0f / TWO_PI) & 0xFFF;
        step = SPELL_WORK(spell, SpellWorkEmit)->seg_length * 49.0f;
        spell->pos[0] -= step * sin_cos_table[pitch + 0x400] * sin_cos_table[yaw];
        spell->pos[1] -= step * sin_cos_table[pitch];
        spell->pos[2] -= step * sin_cos_table[pitch + 0x400] * sin_cos_table[yaw + 0x400];
        if (Spell_WanderToTarget(spell) != 0) {
            spell->timer = 1;

            return;
        }

        if (SPELL_WORK(spell, SpellWorkEmit)->branch_chance < rand() % 100) {
            item_w44_c_copy_block64(&spell->max_timer, &effect_particle_params);
            effect_particle_params.unk_14 = 100;
            effect_particle_extra.color[2] = 0.05f;
            width = effect_particle_extra.color[0];
            if (width > 0.25f) {
                width *= 0.75f;
            }

            effect_particle_extra.color[0] = width;
            length = effect_particle_extra.color[1];
            if (length > 0.25f) {
                length *= 0.75f;
            }

            effect_particle_extra.color[1] = length;
            ring_act_steer_target(spell, &effect_particle_extra);
            effect_w29_b_spawn_spell(0x12, spell->pos, spell->rot, spell->attack, spell->flags)
                    ->meta = spell->meta;
        }
    }

    spell->timer = 2;
}
