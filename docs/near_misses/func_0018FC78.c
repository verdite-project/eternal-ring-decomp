/*
 * func_0018FC78 (0x18FC78): near 293 of 332.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void func_0018FC78(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 size;
    s32 life;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (!(spell->timer & 0x1F)) {
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0x168) {
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 1) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    Vector_Copy(spell->pos, (f32 *)&game_camera);
    spell->pos[1] = player_eye_height_offset[0];
    func_0017C738(spell, 2, 0.6f);
    if (spell->timer < 0xF0) {
        life = (spell->timer >> 1) + 1;
    } else {
        life = 0x78;
    }

    if (!(spell->timer & 7)) {
        effect_particle_params.life = life;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.unk_0C = 0x1E;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0x11;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f + 64.0f;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_10 = -4.0f;
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.color[0] = -0.0f;
        effect_particle_extra.unk_0C = DEG_TO_RAD(10);
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 0.5f;
        scale.vec[0] = size;
        scale.vec[2] = size;
        scale.vec[1] = size;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        Particle_Spawn(0x5D, 0x29, spell->pos, rot, &scale, &color);
    }

    if (!(spell->timer & 7)) {
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = life;
        effect_particle_params.unk_0C = 0x1E;
        effect_particle_params.unk_14 = 0xFA;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0x11;
        effect_particle_params.unk_08 = 0;
        effect_particle_params.unk_10 = 0xFA;
        scale.vec[0] = 0.1f;
        scale.vec[2] = 0.1f;
        scale.vec[1] = 0.1f;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 32.0f + 224.0f;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.unk_0C = DEG_TO_RAD(10);
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_10 = -3.0f;
        effect_particle_extra.color[0] = 0.01f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        Particle_Spawn(0x12, 0x2A, spell->pos, rot, &scale, &color);
    }

    if (!(spell->timer & 0xF)) {
        effect_particle_params.ctrl = 0;
        effect_particle_params.unk_14 = 0x7D0;
        effect_particle_params.unk_10 = 0x7D0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0x11;
        scale.vec[0] = 2.0f;
        scale.vec[2] = 2.0f;
        scale.vec[1] = 2.0f;
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 24.0f;
        effect_particle_extra.unk_04 = spell->pos[0];
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.unk_08 = spell->pos[2];
        effect_particle_extra.unk_0C = DEG_TO_RAD(30);
        effect_particle_extra.unk_10 = -3.0f;
        effect_particle_extra.color[0] = 0.01f;
        rot[0] = effect_particle_extra.color[1];
        effect_particle_extra.color[2] = 0.0f;
        rot[2] = effect_particle_extra.color[1];
        rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        Particle_Spawn(0x5B, 0x2A, spell->pos, rot, &scale, &color);
    }
}
