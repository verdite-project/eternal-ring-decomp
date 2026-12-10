#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void RadialShockwave_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;
    f32 dist;
    f32 angle;
    f32 size;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer % 12 == 0 && spell->timer < 0x19) {
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 64.0f;
        effect_particle_params.life = 0x28;
        effect_particle_params.fade = 0x18;
        effect_particle_params.ctrl = 0;
        rot[0] = HALF_PI;
        rot[1] = rot[2] = 0.0f;
        scale.vec[0] = SPELL_WORK(spell, SpellWorkScale)->scale * 1.75f;
        scale.vec[1] = SPELL_WORK(spell, SpellWorkScale)->scale * 12.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
        Particle_Spawn(0x17, 0x12, spell->pos, rot, scale.vec, color.vec);
    }

    if (spell->timer < 4) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x12;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 64.0f;
        rot[0] = HALF_PI;
        rot[1] = rot[2] = 0.0f;
        for (i = 0; i < 4; i++) {
            dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 250.0f + 150.0f;
            angle = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            scale.vec[0] = 0.0f;
            scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5f + 0.5f) * 2.0f *
                           SPELL_WORK(spell, SpellWorkScale)->scale;
            color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
            Vector_Copy(pos, spell->pos);
            pos[0] -= dist * sinf(angle) * SPELL_WORK(spell, SpellWorkScale)->scale;
            pos[2] -= dist * cosf(angle) * SPELL_WORK(spell, SpellWorkScale)->scale;
            Particle_Spawn(0x17, 0x12, pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer == 0x28) {
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 48.0f;
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0;
        rot[0] = HALF_PI;
        rot[1] = rot[2] = 0.0f;
        scale.vec[0] = SPELL_WORK(spell, SpellWorkScale)->scale;
        color.vec[0] = color.vec[1] = color.vec[2] = 127.0f;
        scale.vec[1] = SPELL_WORK(spell, SpellWorkScale)->scale * 0.0f;
        Particle_Spawn(0x17, 0x12, spell->pos, rot, scale.vec, color.vec);
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 16.0f;
        effect_particle_params.life = 0x64;
        effect_particle_params.fade = 0x3C;
        effect_particle_params.ctrl = 0;
        rot[0] = HALF_PI;
        rot[1] = rot[2] = 0.0f;
        scale.vec[0] = SPELL_WORK(spell, SpellWorkScale)->scale;
        scale.vec[1] = SPELL_WORK(spell, SpellWorkScale)->scale * 10.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 32.0f;
        Particle_Spawn(0x17, 0x12, spell->pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 0x28) {
        effect_particle_params.life = 0x28;
        rot[1] = spell->rot[1];
        effect_particle_extra.unk_00 = 12.0f;
        effect_particle_params.fade = 0xF;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 2.5f;
        rot[0] = rot[2] = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.75f);
        Particle_Spawn(0x23, 0xB, spell->pos, rot, scale.vec, color.vec);
    }

    if (spell->timer >= 0x24) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0x14;
        effect_particle_params.unk_0C = spell->pos[1];
        effect_particle_params.unk_08 = 0;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
        menu_spell_get_palette_color(color.vec, 3, 0.5f);
        for (i = 0; i < 6; i++) {
            effect_particle_extra.unk_00 =
                    ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 7.0f + 5.0f) *
                    SPELL_WORK(spell, SpellWorkScale)->scale;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f) + PI / 4.0f;
            rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sinf(rot[1]) * 25.0f * SPELL_WORK(spell, SpellWorkScale)->scale;
            pos[2] -= cosf(rot[1]) * 25.0f * SPELL_WORK(spell, SpellWorkScale)->scale;
            color.vec[3] = 96.0f;
            size = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.0f + 1.0f) *
                   SPELL_WORK(spell, SpellWorkScale)->scale;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
            effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
            Particle_Spawn(0x22, 0x20, pos, rot, scale.vec, color.vec);
        }

        effect_particle_params.unk_08 = spell->pos[1];
        effect_particle_params.life = 0x28;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl = 0xA;
        for (i = 0; i < 6; i++) {
            size = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 7.0f + 8.0f) *
                   SPELL_WORK(spell, SpellWorkScale)->scale;
            effect_particle_extra.unk_08 = 0.0f;
            effect_particle_extra.unk_00 = size;
            effect_particle_extra.unk_04 = -size / 30.0f;
            effect_particle_extra.unk_10 = 25.0f;
            scale.vec[0] = SPELL_WORK(spell, SpellWorkScale)->scale;
            scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f + 5.0f) *
                           SPELL_WORK(spell, SpellWorkScale)->scale;
            rot[0] = rot[2] = 0.0f;
            rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.02f);
            menu_spell_get_palette_color(color.vec, 3, 1.0f);
            Particle_Spawn(0xC, 0x2C, spell->pos, rot, scale.vec, color.vec);
        }
    }
}
