/* Ring spell ground snap and core orb helpers (part 4: 0x001B9918 - 0x001B9A38). */
#include "common.h"
#include "ui/ui_menu.h"
#include "game/enemy.h"
#include "game/math.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/ui.h"
#include "game/effect.h"

s32 ui_menu_effect_is_above_ground(Spell *spell, f32 *out_pos) {
    return ui_menu_effect_snap_to_ground(spell, out_pos) != 0;
}

s32 ui_menu_effect_snap_to_ground(Spell *spell, f32 *out_pos) {
    f32 ground_y;

    if (effect_w29_b_check_floor(out_pos, &ground_y) == 0) {
        spell->pos[1] = ground_y + 125.0f;
        Vector_Copy(out_pos, spell->pos);
        out_pos[1] -= 1536.0f;

        return 0;
    }

    return 1;
}

void ui_menu_effect_spawn_core_orb(Spell *spell) {
    Vec4 scale;
    Vec4 color;

    scale = D_00356020;
    color = D_003560D0;
    effect_particle_params.life = 0xA;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    SPELL_AS(spell, SpellEffectState)->effect =
            Particle_Spawn(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
}

void ui_menu_effect_pulse_core_orb(Spell *spell) {
    f32 pulse;
    Particle *orb;

    orb = SPELL_AS(spell, SpellEffectState)->effect;
    pulse = (f32)(sinf(PI - (((f32)(spell->timer % 60U) / 60.0f) * TWO_PI)) * 0.2f + 1.0);
    if (orb != NULL) {
        orb->scale[0] = orb->scale[1] = orb->scale[2] = pulse;
    }
}
