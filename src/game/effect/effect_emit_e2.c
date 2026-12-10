/* Blast emitter initializer (0x0018AAB8 - 0x0018AADF). */
#include "common.h"
#include "effect/effect_emit_e.h"
#include "game/sound.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_e_blast_init(Spell *spell) {
    spell->timer = 0xA;
    spell->active_flag = 0;
    sound_ops_a_play_se_3d(0x435, 0x3C006C, spell->pos, 2560.0f);
}
