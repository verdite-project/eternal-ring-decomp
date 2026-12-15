#include "common.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void func_0018B1E8(Spell *spell) {
    Vec4 pos;
    Vec4 scale;
    Vec4 color;
    f32 dist;
    s32 i;

    pos = effect_scale_one_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    for (i = 0; i < 1; i++) {
        spell->target = Spell_FindAimedActor(&dist);
        sound_ops_a_play_se_3d(0x1FC, 0x3C006C, spell->pos, 2560.0f);
        ring_cast_f_place_target_a(spell, pos.vec, dist);
        effect_particle_extra.unk_00 = Vec_Distance3D(spell->pos, pos.vec);
        if (effect_particle_extra.unk_00 < 30.0f) {
            return;
        }

        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = pos.vec[0];
        effect_particle_extra.unk_08 = pos.vec[1];
        effect_particle_params.life = 1;
        effect_particle_params.unk_08 = 2;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x4B;
        effect_particle_extra.unk_0C = pos.vec[2];
        PARTICLE_CTRL_BITS(&effect_particle_params)->top |= 0x81;
        scale.vec[2] = 2.5f;
        effect_particle_params.unk_18 = 0;
        scale.vec[1] = 3.0f;
        scale.vec[0] = 3.0f;
        menu_spell_get_palette_color(color.vec, 8, 1.0f);
        Particle_Spawn(0xB, 0x32, spell->pos, spell->rot, scale.vec, color.vec);
    }

    if (!(dist > 1024.0f)) {
        spell->state = 1;
        spell->timer = 2;
    }
}

void TargetOrbSpell_Burst(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hit;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    rot[3] = 1.0f;
    effect_w29_b_copy_target_pos(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    hit = Spell_CheckHits(spell, 2, 1.0f);
    if (hit != 0) {
        if (hit == 0x100) {
            spell->timer = 1;

            return;
        }
    }

    sound_ops_a_play_se_3d(0x1FD, 0x3C006C, spell->pos, 2560.0f);
    effect_particle_params.life = 0x10;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.5f);
    menu_spell_get_palette_color(color.vec, 8, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 10.0f;
    for (i = 0; i < 4; i++) {
        rot[0] = 0.0f;
        rot[2] = 0.0f;
        rot[1] = i * PI * 0.25f;
        Particle_Spawn(0x17, 0x12, spell->pos, rot, scale.vec, color.vec);
    }

    for (i = 0; i < 4; i++) {
        if (i != 2) {
            rot[0] = i * PI * 0.25f;
            rot[1] = rot[2] = 0.0f;
            Particle_Spawn(0x17, 0x12, spell->pos, rot, scale.vec, color.vec);
        }
    }

    for (i = 1; i < 4; i++) {
        if (i != 2) {
            rot[0] = i * PI * 0.25f;
            rot[1] = HALF_PI;
            rot[2] = 0.0f;
            Particle_Spawn(0x17, 0x12, spell->pos, rot, scale.vec, color.vec);
        }
    }

    effect_particle_params.life = 0x3C;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.fade = 0x37;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 8, 0.5f);
    menu_spell_get_palette_color(color.vec, 8, 1.5f);
    rot[0] = rot[1] = rot[2] = 0.0f;
    scale.vec[1] = scale.vec[0] = 10.0f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, scale.vec, color.vec);
    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = 1.0f;
    for (i = 0; i < 32; i++) {
        effect_particle_extra.unk_00 = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
        effect_particle_extra.unk_04 = 0.2f;
        effect_particle_extra.unk_08 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        rot[0] = HALF_PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * PI;
        rot[1] = PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = 0.0f;
        scale.vec[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.0f + 1.0f;
        Particle_Spawn(2, 0x14, spell->pos, rot, scale.vec, color.vec);
    }
}
