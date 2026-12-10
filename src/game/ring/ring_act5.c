/* Ring seal hold/fade state handlers and XY velocity helper. */
#include "common.h"
#include "ring/ring_act.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "game/item.h"
#include "actor.h"
#include "game/ring.h"

/* retail calls it without arguments and without a prototype */
extern f32 effect_w29_b_calc_launch_pitch();

void ring_act_seal_hold(Spell *spell) {
    RingSeal_EmitSideGlows(spell, spell->timer);
}

void ring_act_seal_fade(Spell *spell) {
    sceVu0FVECTOR color;
    u32 timer;

    menu_spell_get_palette_color(color, 1, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - timer) * 0.0625f);

        return;
    }

    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_act_set_xy_velocity(Spell *spell) {
    f32 angle;

    angle = effect_w29_b_calc_launch_pitch();
    SPELL_WORK(spell, SpellWorkVel)->vel[1] = -spell->meta->speed * sinf(angle);
    SPELL_WORK(spell, SpellWorkVel)->vel[0] = spell->meta->speed * cosf(angle);
}
