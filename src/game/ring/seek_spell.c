#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"
#include "include_asm.h"

void SeekSpell_Chase(Spell *spell) {
    s32 result;

    effect_spell_state_funcs[0](spell);
    spell->timer = 0x3C;
    SeekSpell_EmitGlow(spell);
    result = SeekSpell_TrackTarget(spell);
    switch (result) {
    case 1:
        spell->state = 0;
        spell->timer = SPELL_WORK(spell, SpellWorkSlot)->unk_24;

        return;
    case 2:
        spell->state = 2;
        spell->timer = 2;
        sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        break;
    }
}

void SeekSpell_DestroyTarget(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    Spell *target;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    target = SPELL_AS(spell, SpellTargetSpell)->target_spell;
    scale = D_00356020;
    color = D_00356030;
    if (target != NULL) {
        target->active = 0;
        if ((u8)target->se_slot < 0x50) {
            Sound_StopOrFadeSeSlot(target->se_slot, 0);
        }

        for (i = 0; i < 24; i++) {
            effect_particle_params.life = 0x40;
            effect_particle_extra.unk_00 = 4.0f;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.fade = 0x20;
            effect_particle_params.unk_0C = 999999;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.02f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            scale.vec[2] = 1.0f;
            scale.vec[1] = 1.0f;
            scale.vec[0] = 1.0f;
            color.vec[2] = 192.0f;
            color.vec[1] = 192.0f;
            color.vec[0] = 192.0f;
            Particle_Spawn(0x22, 0x20, spell->pos, rot, scale.vec, color.vec);
        }

        for (i = 0; i < 4; i++) {
            Vector_Copy(pos, spell->pos);
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 20.0f;
            pos[0] -= scale.vec[2] * cosf(rot[0]) * sinf(rot[1]);
            pos[1] -= scale.vec[2] * sinf(rot[0]);
            pos[2] -= scale.vec[2] * cosf(rot[0]) * cosf(rot[1]);
            scale.vec[0] = 0.0f;
            scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 1.0f;
            effect_particle_params.life = 0x1E;
            effect_particle_params.fade = 0x14;
            scale.vec[2] = 1.0f;
            rot[0] = rot[1] = rot[2] = 0.0f;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_10 = 0.0f;
            effect_particle_extra.color[2] = 192.0f;
            effect_particle_extra.color[1] = 192.0f;
            effect_particle_extra.color[0] = 192.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
            Particle_Spawn(1, 0x10, pos, rot, scale.vec, color.vec);
        }
    }
}
