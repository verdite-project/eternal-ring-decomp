/* Ring snare spell fade and actor visibility helpers. */
#include "common.h"
#include "ring/ring_spell.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "game/item.h"
#include "actor.h"
#include "game/ring.h"

void ring_spell_snare_fade(Spell *spell) {
    f32 color[4];
    u32 timer;

    menu_spell_get_palette_color(color, 1, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40U - timer) * 0.0625f);

        return;
    }

    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_spell_snare_hide_actor(Spell *spell) {
    tex_ops_a_select_anim_slot((s32)SPELL_WORK(spell, SpellWorkMove)->active_slot->model, 0);
}

void ring_spell_snare_show_actor(Spell *spell) {
    ModelInstance *actor;

    actor = SPELL_WORK(spell, SpellWorkMove)->active_slot->model;
    if (actor->render_flags & 1) {
        ModelAnim_StepActiveClip(actor);
    }
}
