#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_BankWithTurn(Spell *spell) {
    f32 turn;

    turn = SPELL_WORK(spell, SpellWorkBank)->prev_yaw - spell->rot[1];
    turn -= (turn > PI) ? TWO_PI : ((turn < -PI) ? -TWO_PI : 0.0f);
    SPELL_WORK(spell, SpellWorkBank)->prev_yaw = spell->rot[1];
    spell->rot[2] = spell->rot[2] * 0.9f + turn * 2.0f;
}

INCLUDE_ASM(func_0019D808);
INCLUDE_ASM(func_0019DD48);
INCLUDE_ASM(func_0019E038);
