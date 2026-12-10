/* Spell 6: started by the fan spell's bolt at the actor it struck; while its timer runs it flashes
   a ring, at frame 100 it throws sparks, near its end a few smoke puffs, and now and then a dust
   mote round it. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

void SparkBurstSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 kind;
    s32 i;
    s32 j;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    rot[3] = 1.0f;
    if (spell->timer - 0x14 < 0x32 && !(spell->timer & 7)) {
        effect_particle_params.life = spell->timer;
        effect_particle_extra.unk_00 = 1.0f;
        effect_particle_params.fade = 0x15;
        rot[2] = PI - D_001F5380[game_frame_counter & 0xFF] * TWO_PI;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = 0.1f;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 255.0f;
        Particle_Spawn(5, 0xF, spell->pos, rot, scale.vec, color.vec);
    }

    if (spell->timer == 100) {
        for (j = 0; j < 6; j++) {
            effect_particle_params.life = 0x3C;
            effect_particle_params.unk_0C = spell->pos[1];
            effect_particle_params.fade = 0x1E;
            effect_particle_params.unk_08 = 0x5F;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
            effect_particle_extra.unk_10 =
                    SPELL_AS(spell, SpellWorkScale)->scale *
                    ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.8f + 0.2f);
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            pos[0] = spell->pos[0] +
                     SPELL_AS(spell, SpellWorkScale)->scale *
                             (30.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 60.0f);
            pos[1] = spell->pos[1] +
                     SPELL_AS(spell, SpellWorkScale)->scale *
                             (30.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 60.0f);
            pos[2] = spell->pos[2] +
                     SPELL_AS(spell, SpellWorkScale)->scale *
                             (30.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 60.0f);
            kind = rand() % 2;
            scale.vec[2] = scale.vec[1] = scale.vec[0] = 0.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 64.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 255.0f;
            Particle_Spawn(kind + 0x11, 0x1B, pos, rot, scale.vec, color.vec);
        }
    }

    if (spell->timer < 5) {
        for (i = 0; i < 2; i++) {
            effect_particle_params.life = 0x28;
            effect_particle_params.fade = 0xA;
            effect_particle_params.ctrl = 0;
            rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            scale.vec[1] = 0.0f;
            scale.vec[0] = SPELL_AS(spell, SpellWorkScale)->scale * 6.0f;
            effect_particle_extra.unk_00 =
                    SPELL_AS(spell, SpellWorkScale)->scale *
                    ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 4.0f);
            effect_particle_extra.unk_04 = effect_particle_extra.unk_00 * -0.005;
            effect_particle_extra.unk_08 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
            color.vec[0] = color.vec[1] = color.vec[2] = 127.0f;
            effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                    effect_particle_extra.color[2] = 255.0f;
            Particle_Spawn(0x21, 0x14, spell->pos, rot, scale.vec, color.vec);
        }
    }

    if (!((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) < 0.95f)) {
        effect_particle_params.life = 0x10;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 255.0f;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        Vector_Copy(pos, spell->pos);
        pos[0] += 64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;
        pos[1] += 64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;
        pos[2] += 64.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = scale.vec[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f + 0.5f;
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Particle_Spawn(0x21, 0x10, pos, rot, scale.vec, color.vec);
    }
}
