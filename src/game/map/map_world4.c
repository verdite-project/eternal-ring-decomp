/* Map pillar spell fade and target tracking helpers. */
#include "common.h"
#include "map/map_world.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "game/item.h"
#include "actor.h"
#include "game/map.h"

void map_spell_pillar_fade(Spell *spell) {
    sceVu0FVECTOR color;

    menu_spell_get_palette_color(color, 0, 1.0f);
    if (spell->timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - spell->timer) * 0.0625f);

        return;
    }

    effect_w33_c_spawn_camera_flash(color, (f32)spell->timer / 48.0f);
}

void map_spell_pillar_hide_target(Spell *spell) {
    tex_ops_a_select_anim_slot((s32)SPELL_WORK(spell, SpellWorkMove)->active_slot->model, 0);
}

void map_spell_pillar_sync_target(Spell *spell) {
    ModelInstance *actor;

    actor = SPELL_WORK(spell, SpellWorkMove)->active_slot->model;
    if (actor->render_flags & 1) {
        ModelAnim_StepActiveClip(actor);
    }
}
