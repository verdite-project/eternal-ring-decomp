/* Map vortex spell state dispatcher and charge phase. */
#include "common.h"
#include "map/map_world.h"
#include "math/vu0.h"

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern void ring_spell_snare_hide_target(MapSpellInstance *spell);
extern void ring_spell_snare_release_target(MapSpellInstance *spell);
extern void func_001A3FC8(MapSpellInstance *spell);
extern void ring_cast_h_spawn_orb_a(MapSpellInstance *spell, f32 *color);
extern void func_001A47B0(MapSpellInstance *spell);

void map_spell_vortex_update(MapSpellInstance *spell) {
    D_0034C278[spell->state](spell);
}

void map_spell_vortex_charge(MapSpellInstance *spell) {
    MapSpellVec4 color;
    f32 scale;

    color = D_00355E90;
    if (spell->timer < 0x5BU) {
        scale = (f32)(0x5A - spell->timer) / 90.0f;
    } else {
        scale = 0.0f;
    }

    func_001A47B0(spell);
    Vector_Scale(color.vec, color.vec, scale);
    ring_cast_h_spawn_orb_a(spell, color.vec);
    if (spell->timer == 0xB4) {
        sound_ops_a_play_se_3d(0x206, 0x400060, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->state = 1;
        spell->timer = 0x1F;
        func_001A3FC8(spell);
        ring_spell_snare_hide_target(spell);
        ring_spell_snare_release_target(spell);
    }
}
