#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/effect.h"
#include "game/map.h"
#include "game/ring.h"
#include "game/sound.h"

INCLUDE_ASM(func_00195798);

void PillarSpell_Swirl(Spell *spell) {
    map_spell_pillar_sync_target(spell);
    ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    if (spell->timer == 0xA5) {
        ring_cast_d_spawn_pillar_burst(spell);
    }

    if (spell->timer >= 0x64 && spell->timer < 0xA5) {
        ring_cast_d_spawn_swirl_particle(spell, (f32)(0xA5 - spell->timer) / 65.0f * 512.0f);
    }

    if (spell->timer == 0x3C) {
        sound_ops_a_play_se_3d(0x212, 0x37006C, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->timer = 0x25;
        spell->state = 2;
    }
}

void PillarSpell_Burst(Spell *spell) {
    Vec4 color = effect_color_128_vec4;

    /* retail sets up this spawn colour and never uses it */
    (void)color;
    map_spell_pillar_sync_target(spell);
    ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    if ((spell->timer & 3) == 0) {
        func_001A2BE0(spell, (0x24 - spell->timer) * 64 + 2048);
        func_001A2BE0(spell, (spell->timer - 4) * 64);
    }

    if (spell->timer == 4) {
        func_001A2820(spell);
        sound_ops_a_play_se_3d(0x202, 0x3C007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x204, 0x300060, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->timer = 0x81;
        spell->state = 3;
    }
}

INCLUDE_ASM(func_00195BE0);
