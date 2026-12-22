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

void BeamEffect_Init(Spell *spell) {
    effect_w29_b_set_spell_faction(spell, 0);
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    spell->timer = 1;
}

void BeamEffect_Update(Spell *spell) {
    s32 kinds[4] = { 0x42, 0x43, 0x44, 0x45 };
    f32 rot[4];

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    {
        SpellWorkBeam *beam = SPELL_WORK(spell, SpellWorkBeam);
        sceVu0FVECTOR start = { beam->start[0], beam->start[1], beam->start[2], 1.0f };
        sceVu0FVECTOR end = { beam->end[0], beam->end[1], beam->end[2], 1.0f };
        Vec4 scale = effect_scale_one_vec4;
        Vec4 color = { { 128.0f, 128.0f, 128.0f, 64.0f } };
        f32 dist;
        f32 size;

        Effect_TurnToward(start, rot, end, PI);
        dist = Vec_Distance3D(start, end);
        effect_particle_extra.unk_00 = dist;
        effect_particle_extra.unk_04 = end[0];
        effect_particle_extra.unk_08 = end[1];
        effect_particle_extra.unk_0C = end[2];
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 3;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x64;
        effect_particle_params.unk_18 = 0;
        Particle_SetSpawnControlInline(0);
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.2f + 0.8f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        menu_spell_get_palette_color(color.vec, 4, 2.0f);
        Particle_Spawn(kinds[rand() % 4], 0x3A, start, rot, scale.vec, color.vec);
    }
}
