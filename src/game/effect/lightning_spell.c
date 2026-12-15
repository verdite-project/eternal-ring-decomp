#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void LightningSpell_Aim(Spell *spell) {
    Vec4 target;
    Vec4 scale;
    Vec4 color;
    f32 dist;
    s32 count;

    count = 0;
    target = effect_scale_one_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    do {
        spell->target = Spell_FindAimedActor(&dist);
        sound_ops_a_play_se_3d(0x1FC, 0x3C006C, spell->pos, 2560.0f);
        ring_cast_f_place_target_b(spell, target.vec, dist);
        effect_particle_extra.unk_00 = Vec_Distance3D(spell->pos, target.vec);
        if (effect_particle_extra.unk_00 < 30.0f) {
            return;
        }

        effect_particle_params.ctrl = 0;
        count++;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) |= 0x91;
        effect_particle_extra.unk_04 = target.vec[0];
        effect_particle_params.life = 1;
        effect_particle_extra.unk_08 = target.vec[1];
        effect_particle_extra.unk_0C = target.vec[2];
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x4B;
        effect_particle_params.unk_18 = 0;
        scale.vec[1] = 3.0f;
        scale.vec[0] = 3.0f;
        scale.vec[2] = 2.5f;
        menu_spell_get_palette_color(color.vec, 9, 1.0f);
        Particle_Spawn(0xB, 0x32, spell->pos, spell->rot, &scale, &color);
    } while (count <= 0);

    if (!(dist > 1024.0f)) {
        spell->state = 1;
        spell->timer = 2;
    }
}

void LightningSpell_Strike(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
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
    menu_spell_get_palette_color(effect_particle_extra.color, 9, 0.5f);
    menu_spell_get_palette_color(color.vec, 9, 1.0f);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 10.0f;
    for (i = 0; i < 4; i++) {
        rot[0] = 0.0f;
        rot[2] = 0.0f;
        rot[1] = (f32)i * PI * 0.25f;
        Particle_Spawn(0x17, 0x12, spell->pos, rot, &scale, &color);
    }

    for (i = 0; i < 4; i++) {
        if (i != 2) {
            rot[0] = (f32)i * PI * 0.25f;
            rot[1] = rot[2] = 0.0f;
            Particle_Spawn(0x17, 0x12, spell->pos, rot, &scale, &color);
        }
    }

    for (i = 1; i < 4; i++) {
        if (i != 2) {
            rot[0] = (f32)i * PI * 0.25f;
            rot[1] = HALF_PI;
            rot[2] = 0.0f;
            Particle_Spawn(0x17, 0x12, spell->pos, rot, &scale, &color);
        }
    }

    effect_particle_params.life = 0x3C;
    effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
            0.0f;
    effect_particle_params.fade = 0x37;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 9, 0.5f);
    menu_spell_get_palette_color(color.vec, 9, 1.5f);
    rot[2] = 0.0f;
    rot[1] = 0.0f;
    rot[0] = 0.0f;
    scale.vec[0] = 10.0f;
    scale.vec[1] = 10.0f;
    Particle_Spawn(0x22, 0x10, spell->pos, rot, &scale, &color);
    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = 1.0f;
    for (i = 0; i < 32; i++) {
        effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
        effect_particle_extra.unk_04 = 0.2f;
        effect_particle_extra.unk_08 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 1.0f);
        menu_spell_get_palette_color(color.vec, 5, 0.5f);
        rot[0] = HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI;
        rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        rot[2] = 0.0f;
        scale.vec[1] = 2.0f * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 1.0f;
        Particle_Spawn(2, 0x14, spell->pos, rot, &scale, &color);
    }
}
