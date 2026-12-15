/* Bolt and lightning spell lifecycle helpers (0x0018D168 - 0x0018D2FF). */
#include "common.h"
#include "effect/effect_w32_c.h"
#include "game/item.h"
#include "game/math.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"

void effect_w32_c_bolt_spell_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0x3C;
    spell->max_timer = 0x3C;
    spell->active_flag = 1;
    spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F9, 0x370050, spell->pos, 2560.0f);
}

void effect_w32_c_bolt_spell_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    Spell_CheckHits(spell, 2, 1.0f);
    if ((game_frame_counter & 3) == 0) {
        func_0019E590(spell);
    }

    spell->rot[2] += PI / 32.0f;
    spell->rot[2] -= (spell->rot[2] > PI) ? TWO_PI : ((spell->rot[2] < -PI) ? -TWO_PI : 0.0f);
    if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }
}

void effect_w32_c_lightning_clear(Spell *spell) {
    spell->timer = 1;
    spell->state = 0;
    spell->active_flag = 0;
}

void effect_w32_c_lightning_update(Spell *spell) {
    D_0034C1B8[spell->state](spell);
}
