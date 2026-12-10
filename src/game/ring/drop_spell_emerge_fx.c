#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void func_001A3DD8(Spell *spell) {
    /* retail clears this vector and never uses it */
    f32 pos[4];

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    {
        sceVu0FVECTOR rot = { 0.0f, spell->rot[1], 0.0f, 1.0f };
        Vec4 scale = D_00355E50;
        Vec4 color = effect_color_128_vec4;

        effect_particle_params.life = 0x12C;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        SPELL_WORK(spell, SpellWorkMove)->active_slot =
                Particle_Spawn(0x7B, 0xA, spell->pos, rot, scale.vec, color.vec);
    }
}
