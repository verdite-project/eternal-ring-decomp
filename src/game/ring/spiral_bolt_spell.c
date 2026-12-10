/* Spell 0, the spiral bolt: launch, flight and burst (the states of D_0034C0E0). */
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
#include "include_asm.h"

void SpiralBoltSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x79;
        spell->max_timer = 0x79;
        spell->state = 1;
    }
}

void SpiralBoltSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 wobble;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 1.0f);
    if (hit != 0) {
        switch (hit) {
        case 1:
        case 0x100:
        case 0x200:
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
            spell->timer = 0x1F;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        }
    } else {
        effect_particle_params.life = 2;
        effect_particle_params.fade = 1;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 0.0f;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
        effect_particle_extra.color[0] = 60.0f;
        effect_particle_extra.color[1] = 60.0f;
        effect_particle_extra.color[2] = 92.0f;
        color.vec[0] = 32.0f;
        color.vec[1] = 32.0f;
        color.vec[2] = 32.0f;
        color.vec[3] = 128.0f;
        scale.vec[0] = 1.6f;
        scale.vec[1] = 3.0f;
        Particle_Spawn(0x22, 0x14, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 8;
        effect_particle_extra.unk_00 = 0.12f;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.02f;
        effect_particle_extra.unk_08 = (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
        wobble = D_001F5380[game_frame_counter & 0xFF] * 0.7f;
        rot[2] = 0.1f;
        rot[3] = 1.0f;
        scale.vec[0] = 1.5f;
        rot[0] = -spell->rot[0] + 0.35f - wobble;
        rot[1] = spell->rot[1] + PI + 0.35f - wobble;
        scale.vec[1] = 0.0f;
        effect_particle_extra.color[0] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 160.0f;
        color.vec[0] = 192.0f;
        color.vec[1] = 192.0f;
        color.vec[2] = 192.0f;
        color.vec[3] = 128.0f;
        if (!(game_frame_counter & 1)) {
            Particle_Spawn(4, 0x14, spell->pos, rot, scale.vec, color.vec);
        }

        if (!(spell->timer & 0x1F) || !(spell->timer & 0xF)) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.fade = 0x23;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_00 =
                    SPELL_WORK(spell, SpellWorkMove)->move_speed * sinf(spell->rot[0]) + 0.2f;
            effect_particle_extra.unk_04 = 0.03f;
            effect_particle_extra.unk_08 =
                    (f32)(game_frame_counter & 0x3F) * 0.015625f * TWO_PI + -PI;
            effect_particle_extra.color[0] = 0.0f;
            effect_particle_extra.color[1] = 8.0f;
            effect_particle_extra.color[2] = 8.0f;
            rot[1] = spell->rot[1] + PI + 0.6f - D_001F5380[game_frame_counter & 0xFF] * 1.2f;
            color.vec[0] = 64.0f;
            color.vec[1] = 64.0f;
            rot[2] = 0.0f;
            color.vec[2] = 64.0f;
            color.vec[3] = 128.0f;
            rot[3] = 1.0f;
            scale.vec[1] = 0.0f;
            rot[0] = -HALF_PI;
            scale.vec[0] = 1.0f;
            Particle_Spawn(3, 0x14, spell->pos, rot, scale.vec, color.vec);
        }
    }
}

void SpiralBoltSpell_Burst(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x1E) {
        effect_w29_b_set_spell_faction(spell, 0);
        for (i = 0; i < 24; i++) {
            effect_particle_params.life = 0x40;
            effect_particle_extra.unk_00 = 4.0f;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.fade = 0x20;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.02f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            scale.vec[2] = 1.0f;
            scale.vec[1] = 1.0f;
            scale.vec[0] = 1.0f;
            color.vec[2] = 192.0f;
            color.vec[1] = 192.0f;
            color.vec[0] = 192.0f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, scale.vec, color.vec);
        }

        for (i = 0; i < 4; i++) {
            Vector_Copy(pos, spell->pos);
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 20.0f;
            pos[0] -= scale.vec[2] * cosf(rot[0]) * sinf(rot[1]);
            pos[1] -= scale.vec[2] * sinf(rot[0]);
            pos[2] -= scale.vec[2] * cosf(rot[0]) * cosf(rot[1]);
            scale.vec[0] = 0.0f;
            scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 1.0f;
            effect_particle_params.life = 0x1E;
            effect_particle_params.fade = 0x14;
            scale.vec[2] = 1.0f;
            rot[0] = rot[1] = rot[2] = 0.0f;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.0f;
            effect_particle_extra.color[2] = 192.0f;
            effect_particle_extra.color[1] = 192.0f;
            effect_particle_extra.color[0] = 192.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
            Particle_Spawn(1, 0x10, pos, rot, scale.vec, color.vec);
        }
    }
}
