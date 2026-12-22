#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void TargetSnareSpell_SpawnBeam(f32 *from, f32 *rot, f32 *to) {
    Vec4 scale;
    Vec4 color;

    scale = effect_scale_one_vec4;
    color = D_00355C30;
    effect_particle_extra.unk_00 = Vec_Distance3D(from, to);
    if (!(effect_particle_extra.unk_00 < 50.0f)) {
        effect_particle_extra.unk_04 = to[0];
        effect_particle_extra.unk_08 = to[1];
        effect_particle_extra.unk_0C = to[2];
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x5F;
        effect_particle_params.unk_18 = 0;
        Particle_SetSpawnControlInline(0);
        scale.vec[1] = 1.0f;
        scale.vec[0] = 1.0f;
        scale.vec[2] = 1.5f;
        menu_spell_get_palette_color(color.vec, 9, 2.0f);
        Particle_Spawn(0xB, 0x2B, from, rot, scale.vec, color.vec);
    }
}

void func_001A7130(Spell *spell, f32 scale) {
    f32 pos[4];
    f32 to[4];
    f32 rot[4];
    f32 radius;
    f32 yaw;
    f32 drop;
    s32 angle;
    s32 pitch;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(to, 0, sizeof(to));
    to[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    radius = scale * 512.0f;
    yaw = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (2 * PI);
    angle = (s32)(yaw * 4096.0f / (2 * PI)) & 0xFFF;
    Vector_Copy(pos, spell->pos);
    rot[1] = yaw;
    rot[0] = -PI / 4;
    rot[2] = 0.0f;
    pos[1] -= 1024.0f;
    drop = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 256.0f + 384.0f;
    pos[0] -= radius * sin_cos_table[angle + 0x400];
    pos[2] -= radius * sin_cos_table[angle];
    to[0] = pos[0] - drop * sin_cos_table[0xE00 + 0x400] * sin_cos_table[angle + 0x400];
    to[1] = pos[1] - drop * sin_cos_table[0xE00];
    to[2] = pos[2] - drop * sin_cos_table[0xE00 + 0x400] * sin_cos_table[angle];
    TargetSnareSpell_SpawnBeam(pos, rot, to);
    Vector_Copy(pos, to);
    rot[0] = -1.3744469f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8);
    pitch = (s32)(rot[0] * 4096.0f / (2 * PI)) & 0xFFF;
    to[0] = pos[0] - sin_cos_table[pitch + 0x400] * 1024.0f * sin_cos_table[angle + 0x400];
    to[1] = pos[1] - sin_cos_table[pitch] * 1024.0f;
    to[2] = pos[2] - sin_cos_table[pitch + 0x400] * 1024.0f * sin_cos_table[angle];
    TargetSnareSpell_SpawnBeam(pos, rot, to);
    if ((game_frame_counter & 7) == 0) {
        sound_ops_a_play_se_3d(0x20A, 0x3E0050, pos, 2560.0f);
    }
}

void TargetSnareSpell_SpawnSpinRing(Spell *spell, f32 scale_a, f32 scale_b) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355F40;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    Vector_Scale(scale.vec, scale.vec, scale_a);
    Vector_Scale(color.vec, color.vec, scale_b);
    Vector_Copy(pos, spell->pos);
    pos[1] -= scale_a * 480.0f * 0.9f + 1024.0f;
    rot[0] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter & 0x1FF) * (2 * PI) / 512.0f;
    rot[2] = 0.0f;
    Particle_Spawn(0x8B, 0xA, pos, rot, scale.vec, color.vec);
}

void func_001A75D0(Spell *spell, f32 scale_a, f32 scale_b) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355EB0;
    color = D_00355D90;
    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 4;
    effect_particle_params.fade = 0;
    Vector_Scale(scale.vec, scale.vec, scale_a);
    Vector_Scale(color.vec, color.vec, scale_b);
    Vector_Copy(pos, spell->pos);
    pos[1] -= 1024.0f;
    rot[0] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter & 0x1FF) * (2 * PI) * (1.0f / 512.0f);
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = (f32)(game_frame_counter % 448) * (2 * PI) / 384.0f + -PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter % 384) * (2 * PI) / 384.0f;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = (f32)(game_frame_counter % 320) * (2 * PI) / 384.0f + -PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter % 250) * (2 * PI) / 384.0f;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = (f32)(game_frame_counter % 250) * (2 * PI) / 384.0f + -PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = PI - (f32)(game_frame_counter % 250) * (2 * PI) / 384.0f;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
    Vector_Scale(scale.vec, scale.vec, 1.25f);
    rot[0] = 0.0f;
    rot[1] = (f32)(game_frame_counter % 250) * (2 * PI) / 384.0f + -PI;
    rot[2] = 0.0f;
    Particle_Spawn(0x93, 0xA, pos, rot, scale.vec, color.vec);
}

void func_001A7BD0(Spell *spell) {
    sceVu0FVECTOR rot = { 0.0f, spell->rot[1], 0.0f, 1.0f };
    Vec4 scale = D_00355D80;
    Vec4 color = effect_color_128_vec4;

    effect_particle_params.life = 0x5A;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    SPELL_WORK(spell, SpellWorkMove)->active_slot =
            Particle_Spawn(0x78, 0xA, spell->pos, rot, scale.vec, color.vec);
}
