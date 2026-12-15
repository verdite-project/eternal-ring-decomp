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
#include "game/sound.h"

void ClusterSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = D_00355C70;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    /* retail sets up these spawn vectors and never uses them */
    (void)scale;
    (void)color;
    if (spell->timer < 6) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        Spell_CheckHits(spell, 4, 1.0f);
    }

    if (spell->timer == 0xB) {
        s32 pick = rand() % 2;

        cluster_spell_bursts[pick](spell, spell->pos);
    }
}

void ClusterSpell_BurstGlow(Spell *spell, f32 *pos) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355C70;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 8;
    scale.vec[1] = 1.75f;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            PI / 32.0f;
    scale.vec[0] = 0.5f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.6f);
    menu_spell_get_palette_color(color.vec, 0, 0.1f);
    Particle_Spawn(0x1E, 0x12, pos, spell->rot, scale.vec, color.vec);
    effect_particle_params.life = 0xA;
    effect_particle_params.fade = 6;
    scale.vec[0] = 0.5f;
    effect_particle_params.ctrl = 0;
    scale.vec[1] = 2.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] = 64.0f;
    effect_particle_extra.color[2] = 16.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
    Particle_Spawn(0x1E, 0x12, pos, spell->rot, scale.vec, color.vec);
    for (i = 0; i < 2; i++) {
        effect_particle_params.life = 0x10;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                PI / 32.0f;
        scale.vec[0] = 2.0f;
        scale.vec[1] = 3.75f;
        rot[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.6f);
        menu_spell_get_palette_color(color.vec, 4, 0.1f);
        Particle_Spawn(0x1F, 0x12, pos, rot, scale.vec, color.vec);
    }
}

void ClusterSpell_BurstPuffs(Spell *spell, f32 *pos) {
    Vec4 scale;
    f32 color[4];
    s32 count;

    scale = D_00355C70;
    memset(color, 0, sizeof(color));
    count = rand() % 3 + 2;
    effect_particle_extra.unk_00 = 16.0f;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 8.0f;
    effect_particle_extra.unk_10 = 0.0f;
    while (count != -1) {
        count--;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] =
                        (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f + 64.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 2.0f;
        pos[0] -= 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[1] -= 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[2] -= 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        Particle_Spawn(1, 0x10, pos, spell->rot, scale.vec, color);
        Particle_Spawn(0x22, 0x10, pos, spell->rot, scale.vec, color);
    }
}
