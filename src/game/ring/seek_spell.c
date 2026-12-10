#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"
#include "include_asm.h"

void SeekSpell_Chase(Spell *spell) {
    s32 result;

    effect_spell_state_funcs[0](spell);
    spell->timer = 0x3C;
    func_001B8958(spell);
    result = func_001B8AF0(spell);
    switch (result) {
    case 1:
        spell->state = 0;
        spell->timer = SPELL_WORK(spell, SpellWorkSlot)->unk_24;

        return;
    case 2:
        spell->state = 2;
        spell->timer = 2;
        sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        break;
    }
}

INCLUDE_ASM(func_001AB760);
