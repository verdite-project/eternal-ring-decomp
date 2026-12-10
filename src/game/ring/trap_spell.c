#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/item.h"
#include "game/math.h"
#include "game/enemy.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/core.h"

void TrapSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 3;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x4B1;
        spell->max_timer = 0x4B1;
        spell->state = 1;
    }
}

void TrapSpell_AwaitTrigger(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;
    f32 dist;
    s32 angle;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    alpha = 1.0f;
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    if (spell->timer == 0x4B0) {
        if (ring_cast_e_check_ground_hit(spell) != 0) {
            spell->timer = 1;
            return;
        }
        sound_ops_a_play_se_3d(0x206, 0x3C006C, spell->pos, 2560.0f);
    }

    if (spell->timer >= 0x49D) {
        alpha = (f32)(0x4B0 - spell->timer) / 20.0f;
    } else if (spell->timer < 0x14) {
        alpha = (f32)spell->timer / 20.0f;
    }

    if (spell->timer >= 0x14 && spell->timer < 0x49D) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit = func_0017C738(spell, 2, 1.2f);
        if (hit != 0) {
            switch (hit) {
                case 1:
                case 0x100:
                case 0x200:
                    spell->timer = 0x79;
                    spell->state = 2;
                    effect_w29_b_max_actor_mark(spell->target, 0x78);
                    break;
            }
            return;
        }
    }

    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    rot[0] = HALF_PI;
    rot[1] = rot[2] = 0.0f;
    scale.vec[2] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[0] = 1.0f;
    menu_spell_get_palette_color(color.vec, 3, alpha);
    color.vec[1] *= (sinf((f32)(spell->timer % 120) / 120.0f * TWO_PI) + 1.0f) * 0.5f;
    color.vec[0] = color.vec[1];
    Particle_Spawn(0x5A, 0xA, spell->pos, rot, &scale, &color);
    if (spell->timer == 0x4B0) {
        effect_particle_extra.unk_08 = 0.0f;
        alpha = effect_particle_extra.unk_08;
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        PARTICLE_CTRL_BITS(&effect_particle_params)->top = 1;
        effect_particle_extra.unk_00 = 1.0f;
        effect_particle_extra.unk_04 = 1.0f;
        menu_spell_get_palette_color(color.vec, 4, alpha);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        scale.vec[2] = 1.0f;
        scale.vec[0] = 1.0f;
        scale.vec[1] = alpha;
        rot[2] = alpha;
        rot[1] = alpha;
        rot[0] = alpha;
        Particle_Spawn(0x3A, 0xB, spell->pos, rot, &scale, &color);
    }

    if (spell->timer >= 0x492) {
        dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 75.0f;
        angle = rand() % 4096;
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 1.0f;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = 0.0f;
        Vector_Copy(pos, spell->pos);
        pos[0] -= dist * sin_cos_table[angle];
        pos[2] -= dist * sin_cos_table[angle + 0x400];
        rot[0] = HALF_PI;
        rot[1] = rot[2] = 0.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
        menu_spell_get_palette_color(color.vec, 3, 1.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        Particle_Spawn(2, 0x14, pos, rot, &scale, &color);
    }
}
void TrapSpell_Spring(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x60) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F6, 0x300040, spell->pos, 2560.0f);
    }

    if (!(game_frame_counter & 1)) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[2] = 160.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[0] = 160.0f;
        Vector_Copy(pos, spell->pos);
        pos[0] = spell->pos[0] + (64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
        pos[1] = spell->pos[1] - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 120.0f;
        pos[2] = spell->pos[2] + (64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
        scale.vec[0] = 0.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) / 1.5f + 0.1f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        scale.vec[2] = size;
        scale.vec[1] = size;
        Particle_Spawn(0x21, 0x10, pos, rot, &scale, &color);
    }

    if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);
        for (i = 0; i < 6; i++) {
            s32 r = rand() % 32 + 0x30;

            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.0f;
            scale.vec[0] = 0.0f;
            effect_particle_params.life = r;
            effect_particle_params.fade = r - 4;
            scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0 + 6.0;
            Vector_Copy(pos, spell->pos);
            pos[0] -= 96.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f;
            pos[1] -= (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 64.0;
            pos[2] -= 96.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f;
            menu_spell_get_palette_color(color.vec, 4, 0.0f);
            menu_spell_get_palette_color(effect_particle_extra.color, 4,
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f + 0.5f);
            rot[2] = 0.0f;
            rot[1] = 0.0f;
            rot[0] = 0.0f;
            Particle_Spawn(0xC, 0x10, pos, rot, &scale, &color);
        }
    }

    if (spell->timer > 0x60 && (game_frame_counter & 1)) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0xF;
        effect_particle_params.unk_08 = spell->timer;
        effect_particle_params.ctrl = 0;
        effect_particle_params.unk_0C = spell->pos[1];
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 12.0f + 8.0f;
        effect_particle_extra.unk_10 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5f + 0.25f;
        rot[0] = HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 4.0f);
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        effect_particle_params.ctrl = 0;
        scale.vec[2] = scale.vec[1] = scale.vec[0] = 0.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 128.0f;
        PARTICLE_CTRL_BITS(&effect_particle_params)->top = 1;
        Particle_Spawn(0x27, 0x1B, spell->pos, rot, &scale, &color);
    }
}
