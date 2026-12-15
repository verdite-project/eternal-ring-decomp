#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void RingBind_Strike(Spell *spell) {
    Vec4 color;
    s32 result;

    /* retail copies the colour and never uses it */
    color = effect_color_128_vec4;
    (void)color;
    ring_act_release_target(spell);
    if (spell->timer == 0x38 || spell->timer == 0x62 || spell->timer == 0x94) {
        RingBind_EmitStarBurst(spell);
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        result = Spell_CheckHits(spell, 2, 0.2f);
        if (result != 0) {
            switch (result) {
            case 0x100:
                break;
            case 1:
            case 0x200:
                sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
                break;
            }
        }

        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0xC) {
        RingBind_EmitFinalStarBurst(spell);
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        result = Spell_CheckHits(spell, 4, 0.4f);
        if (result != 0) {
            switch (result) {
            case 0x100:
                break;
            case 1:
            case 0x200:
                sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
                break;
            }
        }

        menu_spell_clear_extra(spell);
    }

    if (spell->timer < 0x11) {
        if (spell->timer == 0x10) {
            sound_ops_a_play_se_3d(0x1FA, 0x3C006C, spell->pos, 2560.0f);
        }

        RingBind_EmitSparks(spell);
    }

    if (spell->timer == 1) {
        spell->timer = 0x1E;
        spell->state = 2;
    }
}
