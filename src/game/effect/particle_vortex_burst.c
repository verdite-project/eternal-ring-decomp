#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

/* Vortex state 3 (D_00330928[3]): burst into one or two flashes in the palette of its magic,
   larger and doubled for the higher values of its unk_01. */
void Particle_BurstVortex(Particle *particle) {
    f32 rot[4];
    Vec4 scale;
    f32 color[4];
    ParticleWorkVortex *vortex;

    vortex = PARTICLE_WORK(particle, ParticleWorkVortex);
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = particle_default_scale;
    memset(color, 0, sizeof(color));
    color[3] = 1.0f;
    effect_particle_params.life = 0x24;
    effect_particle_params.fade = 0xC;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    rot[0] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    rot[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
    switch (magic_info_table[vortex->magic_id].level) {
    case 0:
    case 1:
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)magic_info_table[vortex->magic_id].level * 0.5 + 1.0;
        menu_spell_get_palette_color(color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.0f);
        menu_spell_get_palette_color(
                effect_particle_extra.color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.5f);
        Particle_Spawn(0x22, 0x10, particle->pos, rot, scale.vec, color);
        break;
    case 2:
    case 3:
        menu_spell_get_palette_color(color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.0f);
        menu_spell_get_palette_color(
                effect_particle_extra.color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.75f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = (magic_info_table[vortex->magic_id].level - 2) * 0.5f + 1.25f;
        Particle_Spawn(0x22, 0x10, particle->pos, rot, scale.vec, color);
        scale.vec[0] = 0.0f;
        scale.vec[1] = (magic_info_table[vortex->magic_id].level - 2) * 0.5f + 1.75f;
        Particle_Spawn(0x2A, 0x12, particle->pos, rot, scale.vec, color);
        break;
    case 4:
    case 5:
        menu_spell_get_palette_color(color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.0f);
        menu_spell_get_palette_color(
                effect_particle_extra.color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.75f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = (magic_info_table[vortex->magic_id].level - 4) + 2.0f;
        Particle_Spawn(0x22, 0x10, particle->pos, rot, scale.vec, color);
        menu_spell_get_palette_color(color, (s8)magic_info_table[vortex->magic_id].unk_00, 0.2f);
        menu_spell_get_palette_color(
                effect_particle_extra.color, (s8)magic_info_table[vortex->magic_id].unk_00, 1.5f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = (magic_info_table[vortex->magic_id].level - 4) + 2.0f;
        Particle_Spawn(0x29, 0x12, particle->pos, rot, scale.vec, color);
        break;
    }
}
