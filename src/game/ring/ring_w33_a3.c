/* Ring beam spell init, dispatcher, charge, and fire updates (0x001AF658 - 0x001AF86C). */
#include "common.h"
#include "ring/ring_w33_a.h"
#include "sdk/string.h"
#include "game/ui.h"
#include "game/enemy.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"

void ring_w33_a_init_beam_spell(Spell *spell) {
    spell->state = 0;
    spell->timer = 0xD7;
}

void ring_w33_a_update_beam_spell(Spell *spell) {
    D_0034C788[spell->state](spell);
}

void ring_w33_a_beam_charge_update(Spell *spell) {
    f32 pos[4];
    u32 timer;

    Vector_Copy(pos, stage_actor_model_slots[24].pos);
    pos[1] -= 115.0f;
    ui_menu_effect_step_back_by_rot(pos, stage_actor_model_slots[24].rot);
    Spell_EmitChargeFlashes(spell, pos, stage_actor_model_slots[24].rot);
    timer = spell->timer;
    if (timer == 1) {
        spell->state = timer;
        spell->timer = 0x78;
        ui_menu_effect_aim_player_bones(spell);
    }
}

void ring_w33_a_beam_fire_update(Spell *spell) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    u32 timer;
    f32 scale_factor;

    memset(rot, 0, sizeof(rot));
    timer = spell->timer;
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    if (timer >= 0x1EU) {
        scale_factor = (f32)(0x78U - timer) / 90.0f;
    } else {
        scale_factor = 1.0f;
    }

    ui_menu_effect_aim_player_bones(spell);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(color.vec, color.vec, scale_factor);
    Particle_Spawn(0x4A, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    if (spell->timer == 1) {
        spell->timer = 2;
    }
}
