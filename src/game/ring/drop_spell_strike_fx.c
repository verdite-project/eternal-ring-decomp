#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_001A37C0(Spell *spell) {
    /* retail clears this vector and never uses it */
    f32 pos[4];
    Vec4 rot;
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    rot = D_00355E80;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if ((game_frame_counter & 3) == 0) {
        effect_particle_params.life = 0x20;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = 20.0f;
        Particle_Spawn(0x29, 0x12, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 0x60;
        effect_particle_params.fade = 0x10;
        effect_particle_params.ctrl = 0;
        rot.vec[0] = -(spell->rot[0] + PI / 2);
        rot.vec[0] -= (rot.vec[0] > PI) ? 2 * PI : ((rot.vec[0] < -PI) ? -2 * PI : 0.0f);
        rot.vec[1] = spell->rot[1] + PI;
        rot.vec[1] -= (rot.vec[1] > PI) ? 2 * PI : ((rot.vec[1] < -PI) ? -2 * PI : 0.0f);
        rot.vec[2] = 0.0f;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 2, 1.0f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = 4.0f;
        Particle_Spawn(0x39, 0x12, spell->pos, rot.vec, scale.vec, color.vec);
    }
}

void DropSpell_SpawnShards(Spell *spell) {
    /* retail clears this vector and never uses it */
    f32 pos[4];
    Vec4 rot;
    Vec4 scale;
    Vec4 color;
    f32 *spell_pos;
    s32 i;

    memset(pos, 0, sizeof(pos));
    effect_particle_params.life = 0x60;
    pos[3] = 1.0f;
    rot = D_00355E80;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 0x10;
    effect_particle_params.ctrl = 0;
    Vector_Copy(rot.vec, spell->rot);
    rot.vec[0] = -rot.vec[0];
    rot.vec[1] += PI;
    rot.vec[1] -= (rot.vec[1] > PI) ? 2 * PI : ((rot.vec[1] < -PI) ? -2 * PI : 0.0f);
    spell_pos = spell->pos;
    for (i = 0; i < 3; i++) {
        rot.vec[0] -= PI * 0.375 - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI * 1.5);
        rot.vec[1] -= PI * 0.375 - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI * 1.5);
        scale.vec[0] = 2.0f;
        rot.vec[2] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 2.5f;
        effect_particle_extra.unk_00 = 10.0f;
        effect_particle_extra.unk_04 = -0.05f;
        effect_particle_extra.unk_08 = PI / 128;
        menu_spell_get_palette_color(effect_particle_extra.color, 2, 1.0f);
        menu_spell_get_palette_color(color.vec, 2, 0.5f);
        Particle_Spawn(0x58, 0x14, spell_pos, rot.vec, scale.vec, color.vec);
    }
}
