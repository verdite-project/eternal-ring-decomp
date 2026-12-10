#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void func_001A3FC8(Spell *spell) {
    sceVu0FVECTOR rot = { 0.0f, spell->rot[1], 0.0f, 1.0f };
    Vec4 scale;
    Vec4 color;
    f32 *pos;

    pos = spell->pos;
    scale = D_00355EA0;
    color = effect_color_128_vec4;
    ring_cast_c_snap_pos_to_ground(pos);
    effect_particle_params.life = 0xBE;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    SPELL_WORK(spell, SpellWorkMove)->active_slot =
            Particle_Spawn(0x7A, 0xA, pos, rot, scale.vec, color.vec);
}
