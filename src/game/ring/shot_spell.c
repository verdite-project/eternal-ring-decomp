#include "common.h"
#include "actor.h"
#include "game/ring.h"
#include "include_asm.h"

INCLUDE_ASM(func_001AEC70);

void LobSpell_Init(Spell *spell) {
    SPELL_WORK(spell, SpellWorkFall)->move_speed = 25.0f;
    SPELL_WORK(spell, SpellWorkFall)->gravity = 1.0f;
    spell->timer = 0x12C;
    SPELL_WORK(spell, SpellWorkFall)->vel_y = 0.0f;
    spell->active_flag = 1;
}

INCLUDE_ASM(func_001AEDB8);
