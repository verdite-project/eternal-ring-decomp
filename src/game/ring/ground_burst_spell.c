#include "common.h"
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

void GroundBurstSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    f32 puff_zero;
    f32 ring_zero;
    s32 step;
    s32 i;
    s32 angle;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    step = effect_spell_state_funcs[1](spell);
    if (step == 1) {
        spell->timer = step;

        return;
    }

    Spell_CheckHits(spell, 2, 0.9f);
    if (game_frame_counter % 12 == 0) {
        sound_ops_a_play_se_3d(0x20D, 0x440050, spell->pos, 2560.0f);
        effect_particle_params.life = 24;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 1.0f / 3.0f;
        effect_particle_extra.unk_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 0, 1.5f);
        scale.vec[1] = 0.0f;
        scale.vec[0] = scale.vec[2] = 0.35f;
        Particle_Spawn(0x3A, 0x1F, spell->pos, rot, &scale, &color);
        effect_particle_params.life = 24;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 0.25f;
        effect_particle_extra.unk_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 8, 1.5f);
        scale.vec[1] = 0.0f;
        scale.vec[0] = scale.vec[2] = 0.45f;
        Particle_Spawn(0x3A, 0x1F, spell->pos, rot, &scale, &color);
        effect_particle_params.life = 24;
        effect_particle_params.fade = 8;
        effect_particle_params.unk_0C = 999999;
        effect_particle_params.unk_08 = 0;
        for (i = 0; i < 4; i++) {
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f + 6.0f;
            rot[0] = 1.2f;
            rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
            rot[2] = 0.0f;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sinf(rot[1]) * 32.0f;
            pos[2] -= cosf(rot[1]) * 32.0f;
            size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 1.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
            effect_particle_extra.color[0] = 0.0f;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
            effect_particle_extra.color[1] = effect_particle_extra.color[2] =
                    128.0f / (f32)effect_particle_params.life;
            effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
            Particle_Spawn(0x56, 0x20, pos, rot, &scale, &color);
        }

        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_params.life = 24;
        effect_particle_params.fade = 12;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = -0.1f;
        rot[0] = HALF_PI;
        rot[1] = rot[2] = effect_particle_extra.unk_08;
        for (i = 0; i < 8; i++) {
            angle = rand() % 4096;
            Vector_Copy(pos, spell->pos);
            pos[0] -= sin_cos_table[angle] * 32.0f;
            pos[2] -= sin_cos_table[angle + 0x400] * 32.0f;
            effect_particle_extra.unk_00 =
                    (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f + 12.0f;
            size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 1.0f;
            color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
            effect_particle_extra.color[0] = 0.0f;
            scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
            effect_particle_extra.color[1] = effect_particle_extra.color[2] =
                    128.0f / (f32)effect_particle_params.life;
            effect_particle_extra.unk_10 = size / (f32)effect_particle_params.life;
            Particle_Spawn(2, 0x20, pos, rot, &scale, &color);
        }

        effect_particle_params.life = 24;
        effect_particle_params.fade = 10;
        effect_particle_params.ctrl = 0;
        scale.vec[1] = 3.0f;
        rot[0] = HALF_PI;
        ring_zero = 0.0f;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                ring_zero;
        scale.vec[0] = ring_zero;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = ring_zero;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color.vec, 4, 0.3f);
        Particle_Spawn(0x3B, 0x12, spell->pos, rot, &scale, &color);
    }

    if (!(game_frame_counter & 0x1F)) {
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = 0.0f;
        effect_particle_params.life = 64;
        effect_particle_params.fade = 12;
        PARTICLE_CTRL_BITS(&effect_particle_params)->byte2 = 4;
        effect_particle_extra.color[2] = 32.0f;
        effect_particle_extra.color[1] = 32.0f;
        effect_particle_extra.color[0] = 32.0f;
        puff_zero = effect_particle_extra.unk_10;
        scale.vec[1] = 8.0f;
        color.vec[2] = puff_zero;
        color.vec[1] = puff_zero;
        color.vec[0] = puff_zero;
        scale.vec[0] = puff_zero;
        Vector_Copy(pos, spell->pos);
        pos[0] -= 128.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f;
        pos[1] -= (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f + 128.0f;
        pos[2] -= 128.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f;
        menu_spell_get_palette_color(color.vec, 4, puff_zero);
        Particle_Spawn(0xC, 0x10, pos, spell->rot, &scale, &color);
    }
}
