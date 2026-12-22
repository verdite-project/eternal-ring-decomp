#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "include_asm.h"

void BurstShotSpell_Init(Spell *spell) {
    SPELL_WORK(spell, SpellWorkFall)->gravity = 0.16f;
    SPELL_WORK(spell, SpellWorkFall)->burst_scale = 1.0f;
    spell->timer = 0x78;
    SPELL_WORK(spell, SpellWorkFall)->vel_y = 0.0f;
    spell->active_flag = 1;
}

void BurstShotSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 idx;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Spell_CheckHits(spell, 2, 1.0f);
    effect_spell_state_funcs[2](spell);
    if (spell->timer == 0x78) {
        effect_particle_params.life = spell->timer;
        effect_particle_params.fade = 0x10;
        effect_particle_params.unk_08 = SPELL_WORK(spell, SpellWorkFall)->gravity * 1000.0f;
        effect_particle_extra.unk_00 = 0.75f;
        effect_particle_params.ctrl = 0;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = SPELL_WORK(spell, SpellWorkFall)->burst_scale;
        effect_particle_extra.unk_10 = -0.03f;
        menu_spell_get_palette_color(color.vec, 1, 0.4f);
        effect_particle_extra.color[0] = color.vec[0] / effect_particle_params.life;
        effect_particle_extra.color[1] = color.vec[1] / effect_particle_params.life;
        effect_particle_extra.color[2] = color.vec[2] / effect_particle_params.life;
        rot[0] = PI / 4;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = 0.0f;
        for (i = 0; i < 4; i++) {
            rot[1] += HALF_PI;
            rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
            idx = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sin_cos_table[idx] * 40.0f;
            pos[2] -= sin_cos_table[idx + 0x400] * 40.0f;
            Particle_Spawn(0xC, 0x37, pos, rot, scale.vec, color.vec);
        }
    }
}
