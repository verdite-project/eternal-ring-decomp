/* Spell 1, the hold bolt: launch, flight and the hold on the target it hits (the states of
   D_0034C0F0). */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"

void HoldBoltSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->attack, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x3D;
        spell->max_timer = 0x3D;
        sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    }
}

void HoldBoltSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hit;
    f32 dist;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (spell->timer >= 25 && (hit = Spell_CheckHits(spell, 2, 0.7f)) != 0) {
        ActorCtrl *target = spell->target;

        switch (hit) {
        case 1:
        case 0x200:
            spell->timer = 61;
            spell->state = 2;
            effect_w29_b_max_actor_mark(target, 60);
            spell->active_flag = 0;
            break;
        case 0x100:
            spell->timer = 2;
            spell->state = 3;
            spell->active_flag = 0;
            break;
        }
    } else {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        if (spell->timer < 32) {
            scale.vec[0] = scale.vec[1] = scale.vec[2] = (f32)spell->timer * 0.03125f;
        }

        Particle_Spawn(0x27, 0xA, spell->pos, spell->rot, &scale, &color);
        for (i = 0; i < 4; i++) {
            f32 pitch;
            f32 yaw;
            s32 pitch_idx;
            s32 yaw_idx;

            pitch = spell->rot[0] + PI / 16.0f -
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
            yaw = spell->rot[1] + PI / 16.0f -
                  (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
            pitch = -pitch;
            dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 32.0f + 80.0f;
            pitch_idx = (s32)(pitch * 4096.0f / TWO_PI) & 0xFFF;
            yaw_idx = (s32)((yaw + PI) * 4096.0f / TWO_PI) & 0xFFF;
            Vector_Copy(pos, spell->pos);
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_params.life = 1;
            pos[0] -= dist * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
            pos[1] -= dist * sin_cos_table[pitch_idx];
            pos[2] -= dist * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
            effect_particle_extra.unk_04 = 0.0f;
            effect_particle_extra.unk_08 = 0.0f;
            effect_particle_extra.unk_0C = 0.0f;
            if (spell->timer < 32) {
                scale.vec[0] = scale.vec[1] = scale.vec[2] = (f32)(rand() & 0xFFFF) *
                                                             (1.0f / 65536.0f) * 0.16f *
                                                             ((f32)spell->timer * 0.03125f);
            } else {
                scale.vec[0] = scale.vec[1] = scale.vec[2] =
                        (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.16f;
            }

            Particle_Spawn(0x11, 0xA, pos, spell->rot, &scale, &color);
        }

        if (!(game_frame_counter & 1)) {
            s32 pitch_idx;
            s32 yaw_idx;
            f32 pitch;
            f32 yaw;

            effect_particle_params.life = 32;
            effect_particle_extra.unk_10 = 0.0f;
            effect_particle_params.fade = 12;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] =
                            (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 16.0f + 32.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 16.0f;
            scale.vec[0] = 3.0f;
            scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 4.0f;
            pitch = spell->rot[0] + PI / 8.0f -
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4.0f);
            yaw = spell->rot[1] + PI / 8.0f -
                  (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4.0f);
            pitch = -pitch;
            pitch_idx = (s32)(pitch * 4096.0f / TWO_PI) & 0xFFF;
            yaw_idx = (s32)((yaw + PI) * 4096.0f / TWO_PI) & 0xFFF;
            Vector_Copy(pos, spell->pos);
            pos[0] += sin_cos_table[pitch_idx + 0x400] * 48.0f * sin_cos_table[yaw_idx];
            pos[1] += sin_cos_table[pitch_idx] * 48.0f;
            pos[2] += sin_cos_table[pitch_idx + 0x400] * 48.0f * sin_cos_table[yaw_idx + 0x400];
            Particle_Spawn(0xC, 0x10, pos, spell->rot, &scale, &color);
        }
    }
}

void HoldBoltSpell_Hold(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 floor_y;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
    Particle_Spawn(0x27, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    if (spell->timer == 0x3C) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F6, 0x640040, spell->pos, 2560.0f);
        effect_w29_b_set_spell_faction(spell, 0);
        for (i = 0; i < 16; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_params.fade = 0x10;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 5.0f + 5.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 2.5f;
            effect_particle_extra.unk_10 = 0.02f;
            Vector_Copy(rot, spell->rot);
            rot[0] = -spell->rot[0] + PI / 4.0f -
                     (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
            rot[1] = spell->rot[1] + PI + PI / 4.0f -
                     (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
            rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
            scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
            Particle_Spawn(0xF, 0x20, spell->pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);
        for (i = 0; i < 6; i++) {
            effect_particle_params.life = 0x30;
            effect_particle_params.fade = 0x10;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.ctrl = 0;
            if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
                effect_particle_params.unk_0C = (s32)floor_y;
            } else {
                effect_particle_params.unk_0C = 999999;
            }

            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 3.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 2.5f;
            Vector_Copy(rot, spell->rot);
            rot[0] = 0.0f;
            rot[1] = spell->rot[1] + PI + PI / 4.0f -
                     (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
            rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
            scale.vec[0] = scale.vec[1] = scale.vec[2] =
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25 + 0.25;
            color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
            effect_particle_extra.unk_10 = scale.vec[0] / 48.0f;
            Particle_Spawn(0x28, 0x21, spell->pos, rot, scale.vec, color.vec);
        }
    }

    if (!(game_frame_counter & 3)) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 128.0f;
        Vector_Copy(pos, spell->pos);
        pos[0] += 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[1] += 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[2] += 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f + 0.15f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Particle_Spawn(0x21, 0x10, pos, rot, scale.vec, color.vec);
    }
}
