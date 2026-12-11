/*
 * func_00181838 (0x181838): near 20.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00181838.headers.diff.
 */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_00181838(Spell *spell) {
    s32 kinds[4] = { 0x42, 0x43, 0x44, 0x45 };
    f32 rot[4];

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    {
        sceVu0FVECTOR start = { SPELL_WORK(spell, SpellWorkBeam)->start[0],
            SPELL_WORK(spell, SpellWorkBeam)->start[1], SPELL_WORK(spell, SpellWorkBeam)->start[2], 1.0f };
        sceVu0FVECTOR end = { SPELL_WORK(spell, SpellWorkBeam)->end[0], SPELL_WORK(spell, SpellWorkBeam)->end[1],
            SPELL_WORK(spell, SpellWorkBeam)->end[2], 1.0f };
        Vec4 scale = effect_scale_one_vec4;
        Vec4 color = { { 128.0f, 128.0f, 128.0f, 64.0f } };
        f32 dist;
        f32 size;

        Effect_TurnToward(start, rot, end, PI);
        dist = Vec_Distance3D(start, end);
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = dist;
        effect_particle_extra.unk_04 = end[0];
        effect_particle_extra.unk_08 = end[1];
        effect_particle_extra.unk_0C = end[2];
        effect_particle_params.unk_08 = 3;
        effect_particle_params.life = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x64;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_18 = 0;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.2f + 0.8f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        menu_spell_get_palette_color(color.vec, 4, 2.0f);
        Particle_Spawn(kinds[rand() % 4], 0x3A, start, rot, scale.vec, color.vec);
    }
}
