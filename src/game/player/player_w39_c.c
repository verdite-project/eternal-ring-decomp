/* Player spell initialization helper (0x00199D48 - 0x00199E03). */
#include "common.h"
#include "player/player_w39_c.h"
#include "game/effect.h"
#include "actor.h"
#include "game/item.h"

void player_w39_c_spell_init(PlayerW39CSpell *spell) {
    Vec4 unused_scale;
    Vec4 unused_color;
    f32 dist;
    ActorCtrl *target_actor;

    unused_scale = player_spell_scale_vec4;
    unused_color = effect_color_128_vec4;
    if (menu_spell_find_matching_slot(spell) != NULL ||
            (target_actor = func_0017C500(&dist)) == NULL || dist > 2048.0f ||
            (spell->target = target_actor,
                    ((s32 (*)(PlayerW39CSpell *, f32))ring_cast_b_sync_target_pos)(spell, dist) !=
                            0)) {
        spell->timer = 0x40;
        spell->state = 3;

        return;
    }

    spell->state = 0;
    spell->timer = 0xB4;
    effect_w29_b_set_active_actor_marks(0x10E);
}
