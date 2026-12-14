/* The wave spell's states after its init: spin, gather, strike and fade. */
#include "common.h"
#include "include_asm.h"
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

INCLUDE_ASM(func_0019A4C0);
INCLUDE_ASM(func_0019A7E8);

void WaveSpell_Strike(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    s32 damage;
    s32 unused;
    s32 i;

    /* Retail draws rand() % 10 and drops the result. */
    unused = rand() % 10;
    (void)unused;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    target = spell->target;
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3C && target != NULL) {
        damage = target->health >= 1 ? target->health : 1;
        target->hit_damage += damage;
        if (((spell->flags & 0x300) >> 8) == 1) {
            target->player_damage += damage;
        }
    }

    if (spell->timer == 0x3C) {
        for (i = 0; i < 3; i++) {
            effect_particle_params.life = 0x1C;
            scale.vec[1] = 8.0f;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            scale.vec[0] = effect_particle_extra.unk_04 = effect_particle_extra.unk_08 =
                    effect_particle_extra.unk_0C = 0.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927f + -1.5707963705062866;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
            rot[2] = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 9, 1.0f);
            menu_spell_get_palette_color(color.vec, 9, 0.0f);
            Particle_Spawn(0x29, 0x12, spell->pos, rot, &scale, &color);
            sound_ops_a_play_se_3d(0x1FA, 0x300070, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 0x2D) {
        for (i = 0; i < 32; i++) {
            effect_particle_params.life = 0x60;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.fade = 0x20;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.unk_10 = 0.08f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.356194555759429931640625 +
                     -0.785398185253143310546875;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f + -3.1415927f;
            scale.vec[2] = 4.0f;
            scale.vec[1] = 4.0f;
            scale.vec[0] = 4.0f;
            color.vec[2] = 192.0f;
            color.vec[1] = 192.0f;
            color.vec[0] = 192.0f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, &scale, &color);
        }
    }

    if (spell->timer >= 0x23 && !(game_frame_counter & 1)) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f + 8.0f;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        Vector_Copy(pos, spell->pos);
        rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831855f;
        scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f + 32.0f;
        pos[0] -= scale.vec[2] * cosf(rot[0]) * sinf(rot[1]);
        pos[1] -= scale.vec[2] * sinf(rot[0]);
        pos[2] -= scale.vec[2] * cosf(rot[0]) * cosf(rot[1]);
        effect_particle_params.life = rand() % 5 + 0xF;
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 1.0f);
        menu_spell_get_palette_color(color.vec, 5, 0.0f);
        Particle_Spawn(1, 0x10, pos, rot, &scale, &color);
    }
}

void func_0019B270(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 zero;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    func_0017C738(spell, 2, 1.0f);
    sound_ops_a_play_se_3d(0x208, 0x370040, spell->pos, 2560.0f);
    effect_particle_params.life = 0x14;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 128.0f;
    effect_particle_extra.color[2] = 96.0f;
    effect_particle_extra.color[1] = 96.0f;
    color.vec[0] = 192.0f;
    color.vec[2] = 144.0f;
    color.vec[1] = 144.0f;
    for (i = 0; i < 16; i++) {
        scale.vec[0] = scale.vec[1] = scale.vec[2] =
                (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f + 0.1f;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 2.0f;
        effect_particle_extra.unk_04 =
                effect_particle_extra.unk_00 * -0.25f / (f32)effect_particle_params.life;
        rot[2] = (f32)i * 6.2831855f * 0.0625f;
        Particle_Spawn(0x25, 0xC, spell->pos, rot, &scale, &color);
    }

    effect_particle_extra.unk_10 = 0.0f;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[0] = 160.0f;
    effect_particle_extra.color[1] = 176.0f;
    effect_particle_extra.color[2] = 192.0f;
    zero = effect_particle_extra.unk_10;
    rot[2] = zero;
    color.vec[1] = color.vec[0] = 64.0f;
    rot[1] = zero;
    rot[0] = zero;
    scale.vec[0] = zero;
    color.vec[2] = 96.0f;
    rot[3] = 1.0f;
    scale.vec[1] = 2.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, &scale, &color);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    Particle_Spawn(0x17, 0x10, spell->pos, rot, &scale, &color);
}
