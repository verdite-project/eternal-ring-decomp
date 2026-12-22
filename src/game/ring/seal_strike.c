#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void RingSeal_Strike(Spell *spell) {
    s32 result;

    RingSeal_EmitStrikeGlows(spell, spell->timer);
    if (spell->timer >= 2) {
        return;
    }

    spell->state = 1;
    spell->timer = 0x9C;
    RingSeal_EmitStarBurst(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    result = Spell_CheckHits(spell, 2, 0.75f);
    if (result == 0) {
        return;
    }

    switch (result) {
    case 0x100:
        break;
    case 1:
    case 0x200:
        sound_ops_a_play_se_3d(0x1F5, 0x480080, spell->pos, 2560.0f);
        break;
    }
}

void RingSeal_Restrike(Spell *spell) {
    s32 result;

    RingSeal_EmitRestrikeGlows(spell, spell->timer);
    if (spell->timer >= 2) {
        return;
    }

    spell->timer = 0x5B;
    spell->state = 2;
    RingSeal_EmitStarBurst(spell);
    menu_spell_clear_extra(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    result = Spell_CheckHits(spell, 2, 0.25f);
    if (result == 0) {
        return;
    }

    switch (result) {
    case 0x100:
        break;
    case 1:
    case 0x200:
        sound_ops_a_play_se_3d(0x1F5, 0x480080, spell->pos, 2560.0f);
        break;
    }
}
