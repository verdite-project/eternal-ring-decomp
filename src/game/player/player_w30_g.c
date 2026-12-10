/* Player spell state dispatcher (0x001901F0 - 0x00190233). */
#include "common.h"
#include "player/player_w30_g.h"
#include "game/effect.h"

void player_w30_g_spell_update(PlayerW30GSpell *spell) {
    /* the view type is not a Spell yet */
    CALL_UNPROTOTYPED(void, effect_w33_c_find_spell_target, (PlayerW30GSpell *))(spell);
    D_0034C1E8[spell->state](spell);
}
