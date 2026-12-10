#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void TrailEmitter_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 offset;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    if (game_frame_counter % spell->max_timer < (u32)spell->sub_timer) {
        effect_particle_params.unk_0C = spell->state;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 1.0f;
        Vector_Copy(pos, spell->pos);
        offset = SPELL_WORK(spell, SpellWorkScale)->scale * 0.5f -
                 SPELL_WORK(spell, SpellWorkScale)->scale * ((rand() & 0xFFFF) * (1.0f / 65536.0f));
        pos[0] -= offset * sinf(spell->rot[1] + HALF_PI);
        pos[2] -= offset * cosf(spell->rot[1] + HALF_PI);
        rot[1] = spell->rot[1];
        rot[0] = 0.0f;
        rot[2] = 0.0f;
        scale.vec[2] = 4.0f;
        scale.vec[0] = 4.0f;
        scale.vec[1] = 0.0f;
        color.vec[0] = color.vec[1] = color.vec[2] = 16.0f;
        color.vec[3] = 96.0f;
        if (game_frame_counter & 1) {
            effect_particle_extra.color[0] = 112.0f;
            effect_particle_extra.color[1] = D_001F5380[game_frame_counter & 0xFF] * 16.0f + 112.0f;
            effect_particle_extra.color[2] = D_001F5380[game_frame_counter & 0xFF] * 32.0f + 96.0f;
        } else {
            effect_particle_extra.color[2] = D_001F5380[game_frame_counter & 0xFF] * 32.0f + 32.0f;
            effect_particle_extra.color[0] = 56.0f;
            effect_particle_extra.color[1] = D_001F5380[game_frame_counter & 0xFF] * 8.0f + 48.0f;
        }

        Particle_Spawn(9, 0x1D, pos, rot, scale.vec, color.vec);
    }
}
