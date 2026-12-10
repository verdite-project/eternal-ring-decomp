/* Ring bind hold/fade, target hide/release, and seal init/dispatch handlers. */
#include "common.h"
#include "ring/ring_act.h"
#include "game/gfx.h"
#include "game/ring.h"
#include "game/effect.h"
#include "game/item.h"
#include "actor.h"

extern s32 ring_cast_i_sync_target_pos(Spell *spell);

void ring_act_bind_hold(void) {}

void ring_act_bind_fade(Spell *spell) {
    sceVu0FVECTOR color;
    u32 timer;

    menu_spell_get_palette_color(color, 0, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - timer) * 0.0625f);

        return;
    }

    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_act_hide_target(Spell *spell) {
    tex_ops_a_select_anim_slot((s32)SPELL_WORK(spell, SpellWorkVel)->active_slot->model, 0);
}

void ring_act_release_target(Spell *spell) {
    ModelInstance *actor;

    actor = SPELL_WORK(spell, SpellWorkVel)->active_slot->model;
    if (actor->render_flags & 1) {
        func_001132B0((s32)actor);
    }
}

void ring_act_seal_init(Spell *spell) {
    f32 dist;
    ActorCtrl *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
            (target_actor = func_0017C500(&dist)) == NULL || dist > 2048.0f ||
            (spell->target = target_actor, ring_cast_i_sync_target_pos(spell) != 0)) {
        spell->timer = 0x40;
        spell->state = 3;

        return;
    }

    spell->timer = 0x3C;
    spell->state = 0;
    spell->active_flag = 1;
    effect_w29_b_max_actor_mark(target_actor, 0x131);
}

void ring_act_seal_update(Spell *spell) {
    D_0034C300[spell->state](spell);
}
