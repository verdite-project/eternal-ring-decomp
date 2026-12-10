/* Ring cast expanding ring burst helper (part 4: 0x001A40A0 - 0x001A4270). */
#include "common.h"
#include "ring/ring_cast_h.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/item.h"
#include "actor.h"
#include "game/ring.h"

void ring_cast_h_spawn_rings_a(Spell *spell) {
    f32 probe[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;
    f32 *spell_pos;

    spell_pos = spell->pos;
    memset(probe, 0, sizeof(probe));
    probe[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    effect_particle_params.life = 0x50;
    scale = D_00355E20;
    color = D_00355E30;
    vel[1] = spell->rot[1];
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    vel[3] = 1.0f;
    vel[0] = vel[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    effect_particle_extra.unk_00 = 24.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 5.0f;
    Particle_Spawn(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.unk_00 = 16.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 8.0f;
    Particle_Spawn(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.unk_00 = 8.5f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_04 = 10.0f;
    Particle_Spawn(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
}
