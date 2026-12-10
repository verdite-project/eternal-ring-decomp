#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void PillarSpell_SpawnBurst(Spell *spell) {
    f32 at[4]; /* retail clears this vector and never uses it */
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(at, 0, sizeof(at));
    at[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355E20;
    color = D_00355E30;
    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0xF;
    effect_particle_extra.unk_08 = PI / 32;
    effect_particle_extra.unk_04 = PI / 32;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.5f);
    menu_spell_get_palette_color(color.vec, 0, 0.25f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 15.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, rot, scale.vec, color.vec);
    effect_particle_params.life = 0x96;
    effect_particle_params.fade = 0x3C;
    effect_particle_extra.unk_08 = PI / 16;
    effect_particle_extra.unk_04 = PI / 16;
    effect_particle_extra.unk_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 0, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 22.5f;
    Particle_Spawn(0x1E, 0x12, spell->pos, rot, scale.vec, color.vec);
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 8, 0.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 21.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, rot, scale.vec, color.vec);
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 0.5f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 12.0f;
    Particle_Spawn(0x8B, 0x12, spell->pos, rot, scale.vec, color.vec);
    for (i = 3; i >= 0; i--) {
        effect_particle_params.life = 0x30;
        effect_particle_params.ctrl = 0;
        effect_particle_params.fade = 0x10;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 20.0f;
        rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.6f);
        menu_spell_get_palette_color(color.vec, 4, 0.4f);
        Particle_Spawn(0x29, 0x12, spell->pos, rot, scale.vec, color.vec);
    }
}

INCLUDE_ASM(func_001A2BE0);
