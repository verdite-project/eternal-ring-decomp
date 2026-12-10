#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/ring.h"

void func_001A3490(Spell *spell, f32 fall, f32 rise) {
    f32 pos[4];
    f32 rot[4];

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    {
        f32 scale[4] = { 8.0f, fall * 8.0f, 8.0f, 1.0f };
        Vec4 color = effect_color_128_vec4;

        rot[0] = rot[2] = 0.0f;
        rot[1] = PI - (f32)(game_frame_counter % 60) * (2 * PI) / 60.0f;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        Vector_Scale(color.vec, color.vec, rise);
        Particle_Spawn(0x95, 0xA, spell->pos, rot, scale, color.vec);
    }
}

void func_001A3608(Spell *spell) {
    sceVu0FVECTOR rot = { 0.0f, spell->rot[1], 0.0f, 1.0f };
    Vec4 scale;
    Vec4 color;
    f32 *pos;

    pos = spell->pos;
    scale = D_00355E50;
    color = effect_color_128_vec4;
    ring_cast_h_snap_pos_to_ground_a(pos);
    effect_particle_params.life = 0x118;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    SPELL_WORK(spell, SpellWorkMove)->active_slot =
            Particle_Spawn(0x7C, 0xA, pos, rot, scale.vec, color.vec);
}
