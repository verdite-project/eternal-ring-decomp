#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/sound.h"

void BarrierSpell_Init(Spell *spell) {
    Spell *preset;

    player_render_work.aura_timers[AURA_BLESS] = 0x258;
    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x206, 0x320050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        printf("barrier redo!!\n");
        *spell = *preset;
        player_render_work.aura_timers[AURA_BLESS] = 0x23A;
        spell->timer = 2;
        preset->active = 0;

        return;
    }

    effect_w45_a_offset_pos_by_rot(spell, 0.0f);
    spell->timer = 2;
    spell->pos[1] = player_render_work.eye_height_offset;
    spell->active_flag = 0;
    spell->state = 0;
}

void BarrierSpell_Update(Spell *spell) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 fade;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355DD0;
    color = effect_color_128_vec4;
    if (player_render_work.aura_timers[AURA_BLESS] >= 0x23A) {
        fade = (f32)(0x258 - player_render_work.aura_timers[AURA_BLESS]) / 30.0f;
    } else if (player_render_work.aura_timers[AURA_BLESS] < 0x1F) {
        fade = (f32)player_render_work.aura_timers[AURA_BLESS] / 30.0f;
    } else {
        fade = 1.0f;
    }

    Vector_Copy(spell->pos, &game_camera);
    effect_particle_params.life = 1;
    spell->pos[1] = player_render_work.eye_height_offset;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(&color, &color, fade);
    Particle_Spawn(0x4A, 0xA, spell->pos, rot, &scale, &color);
    if (player_render_work.aura_timers[AURA_BLESS] > 0) {
        spell->timer = 2;
    }
}
