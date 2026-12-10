/* Map drop spell flash, fade, and target vertical offset helpers. */
#include "common.h"
#include "map/map_world.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "game/item.h"
#include "actor.h"
#include "game/map.h"

void map_spell_drop_flash(Spell *spell) {
    Vec4 color;
    f32 alpha;

    color = effect_color_128_vec4;
    if (spell->timer < 0x41U) {
        alpha = (f32)spell->timer * 0.015625f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }
}

void map_spell_drop_fade(Spell *spell) {
    sceVu0FVECTOR color;

    menu_spell_get_palette_color(color, 2, 1.0f);
    if (spell->timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - spell->timer) * 0.0625f);

        return;
    }

    effect_w33_c_spawn_camera_flash(color, (f32)spell->timer / 48.0f);
}

void map_spell_drop_hide_target(Spell *spell) {
    tex_ops_a_select_anim_slot((s32)SPELL_WORK(spell, SpellWorkMove)->active_slot->model, 0);
}

void map_spell_drop_offset_target(Spell *spell, f32 offset_y) {
    Particle *slot;
    ModelInstance *actor;

    slot = SPELL_WORK(spell, SpellWorkMove)->active_slot;
    actor = slot->model;
    slot->pos[1] = spell->pos[1] - offset_y;
    if (actor->render_flags & 1) {
        ModelAnim_StepActiveClip(actor);
    }
}
