/* The bolt spell's flight and burst (states 0 and 1 of D_0034C2C0). */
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

void BoltSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 grow;
    f32 size;

    grow = 1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (Spell_CheckHits(spell, 2, 0.5f) != 0) {
        spell->timer = 2;
        spell->state = 1;

        return;
    }

    if (spell->timer <= 0x10) {
        grow = (f32)spell->timer * 0.0625f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 4;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    color.vec[0] = 64.0f;
    color.vec[1] = 128.0f;
    color.vec[2] = 160.0f;
    size = (sinf((f32)(game_frame_counter & 0xF) * 0.0625f * 6.2831855f + -3.1415927f) + 2.0f) *
                   0.25f +
           1.0f;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
    Vector_Scale(&scale, &scale, grow);
    Particle_Spawn(0x21, 9, spell->pos, spell->rot, &scale, &color);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    color.vec[0] = 64.0f;
    color.vec[1] = 128.0f;
    color.vec[2] = 160.0f;
    size = (sinf((f32)(game_frame_counter & 0xF) * 0.0625f * 6.2831855f + -3.1415927f) + 2.0f) *
                   0.25f +
           1.0f;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
    Vector_Scale(&scale, &scale, grow);
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, &scale, &color);
}

void BoltSpell_Burst(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355C30;
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 2;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 7.2f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, &scale, &color);
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    alpha = effect_particle_extra.unk_04;
    effect_particle_params.life = 0xF;
    effect_particle_params.fade = 5;
    PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 |= 4;
    effect_particle_extra.unk_00 = 10.0f;
    rot[1] = alpha;
    rot[0] = alpha;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = rot[3] = 1.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, alpha);
    for (i = 0; i < 6; i++) {
        rot[2] = ((f32)i / 6.0f + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5235988f) *
                         6.2831855f +
                 -1.5707964f;
        Particle_Spawn(0xC, 0xC, spell->pos, rot, &scale, &color);
    }
}
