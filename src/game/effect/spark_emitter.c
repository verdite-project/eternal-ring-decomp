#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"

void SparkEmitter_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    if (game_frame_counter % SPELL_AS(spell, SpellSparkEmitter)->interval == 0) {
        rot[0] = (f32)((rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.1 + (HALF_PI - 0.05);
        rot[1] = 0.0f;
        rot[2] = (f32)((rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI;
        effect_particle_params.life = SPELL_AS(spell, SpellSparkEmitter)->life;
        effect_particle_params.ctrl = 0;
        scale.vec[2] = SPELL_AS(spell, SpellSparkEmitter)->scale;
        scale.vec[1] = SPELL_AS(spell, SpellSparkEmitter)->scale;
        scale.vec[0] = SPELL_AS(spell, SpellSparkEmitter)->scale;
        effect_particle_extra.unk_00 = SPELL_AS(spell, SpellSparkEmitter)->extra_00;
        effect_particle_extra.unk_10 = 0.0375f;
        color.vec[3] = 127.0f;
        color.vec[2] = 127.0f;
        color.vec[1] = 127.0f;
        color.vec[0] = 127.0f;
        if (SPELL_AS(spell, SpellSparkEmitter)->unk_10 != 0) {
            PARTICLE_CTRL_BYTE(&effect_particle_params, 2) = 4;
        } else {
            PARTICLE_CTRL_BYTE(&effect_particle_params, 2) = 0;
        }

        Particle_Spawn(5, 0x27, spell->pos, rot, &scale, &color);
    }

    spell->timer = 2;
}
