#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/string.h"

void HoverOrbSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x169;
    }
}

INCLUDE_ASM(func_00189A00);

void HoverOrbSpell_Land(Spell *spell) {
    f32 floor_y;

    if (spell->timer == 0x2D) {
        if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
            spell->pos[1] = floor_y;
        }

        sound_ops_a_play_se_3d(0x1FA, 0x3C006C, spell->pos, 4096.0f);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer >= 0x1F) {
        func_0017C738(spell, 4, 1.0f);
    }

    func_0019D808(spell);
    func_0019DD48(spell);
    func_0019E038(spell);
}
