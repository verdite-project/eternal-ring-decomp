/* Ring cast K target-snare flash, fade, and target visibility helpers (0x0019A288 - 0x0019A408). */
#include "common.h"
#include "ring/ring_cast_k.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/ring.h"
#include "actor.h"

void ring_cast_k_snare_flash(RingCastKSpell *spell) {
    f32 color[4];
    f32 alpha;

    if (spell->timer < 0x41U) {
        alpha = (f32)spell->timer * 0.015625f;
        color[0] = color[1] = color[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color, alpha);
    }
}

void ring_cast_k_snare_fade(RingCastKSpell *spell) {
    f32 color[4];
    u32 timer;

    menu_spell_get_palette_color(color, 5, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40U - timer) * 0.0625f);

        return;
    }

    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_cast_k_hide_target(Spell *spell) {
    tex_ops_a_select_anim_slot((s32)SPELL_WORK(spell, SpellWorkVel)->active_slot->model, 0);
}

void ring_cast_k_release_target(Spell *spell) {
    ModelInstance *actor;

    actor = SPELL_WORK(spell, SpellWorkVel)->active_slot->model;
    if (actor->render_flags & 1) {
        ModelAnim_StepActiveClip(actor);
    }
}
