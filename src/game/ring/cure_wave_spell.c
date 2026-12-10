/* The cure wave spell: its update, its screen flash and its screen sprites. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void func_00197850(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    /* retail sets up these spawn vectors and never uses them */
    (void)scale;
    if (spell->timer - 0x60 < 0x11U) {
        alpha = (f32)(0x70 - spell->timer) * 0.0625f;
        color.vec[0] = color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    } else if (spell->timer - 0x40 < 0x20U) {
        f32 blend;

        blend = (f32)(spell->timer - 0x40) * 0.03125f;
        color.vec[0] = 0.0f;
        color.vec[1] = (1.0f - blend) * 24.0f;
        color.vec[2] = (1.0f - blend) * 16.0f + blend * 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, 1.0f);
    } else if (spell->timer - 0x20 < 0x20U) {
        f32 blend;

        blend = (f32)(spell->timer - 0x20) * 0.03125f;
        color.vec[0] = (1.0f - blend) * 32.0f;
        color.vec[1] = (1.0f - blend) * 32.0f + blend * 24.0f;
        color.vec[2] = (1.0f - blend) * 32.0f + blend * 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, 1.0f);
    } else {
        alpha = (f32)spell->timer * 0.03125f;
        color.vec[2] = color.vec[1] = color.vec[0] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer - 0x59 < 0x10U) {
        CureWaveSpell_SpawnSprites();
    }

    if (spell->timer == 0x20) {
        for (i = 7; i >= 0; i--) {
            game_work_state.status_timers[i] = 0;
        }
    }
}

void CureWaveSpell_SpawnCastSprites(void) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 i;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    for (i = 0; i < 8; i++) {
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x2D;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 0xF;
        scale.vec[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 0.25;
        scale.vec[1] = scale.vec[0] * 0.75;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 1;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 =
                scale.vec[0] * 16.0f;
        pos[0] = (rand() % 640 + 1728) * 16;
        pos[1] = (rand() % 112 + 2272) * 16;
        pos[2] = 16777200.0f;
        pos[3] = 0.0f;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 =
                0x6007E1859930B5C0ULL;
        effect_particle_extra.unk_00 = 0.001f;
        effect_particle_extra.unk_04 = 0.001f;
        effect_particle_extra.unk_08 = 0.999f;
        effect_particle_extra.unk_0C = 0.999f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        Particle_Spawn(0x69, 0x35, pos, rot, &scale, &color);
    }

    for (i = 0; i < 32; i++) {
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x3C;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 0x14;
        scale.vec[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25 + 0.05;
        scale.vec[1] = scale.vec[0] * 0.75;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 1;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 =
                scale.vec[0] * 64.0f;
        pos[0] = (rand() % 640 + 1728) * 16;
        pos[1] = (rand() % 64 + 2272) * 16;
        pos[2] = 16777200.0f;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 =
                0x6007C8059D30B140ULL;
        effect_particle_extra.unk_08 = 0.749999f;
        effect_particle_extra.unk_0C = 0.999999f;
        pos[3] = 0.0f;
        effect_particle_extra.unk_00 = 0.5f;
        effect_particle_extra.unk_04 = 0.5f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        Particle_Spawn(0x69, 0x35, pos, rot, &scale, &color);
    }
}

void CureWaveSpell_SpawnSprites(void) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x3C;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 0x1E;
    scale.vec[0] = 0.0f;
    scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 1.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 = 0;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
    effect_particle_extra.unk_00 = 1e-06f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 0;
    pos[2] = 16777200.0f;
    effect_particle_extra.unk_04 = 1e-06f;
    pos[3] = 0.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 = 0x6007E105DD40B5A0ULL;
    effect_particle_extra.unk_08 = 0.999999f;
    effect_particle_extra.unk_0C = 0.999999f;
    menu_spell_get_palette_color(color.vec, 3, 0.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.5f);
    pos[0] = (2368.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 640.0f) * 16.0f;
    pos[1] = (2160.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 224.0f) * 16.0f;
    Particle_Spawn(0x2A, 0x35, pos, rot, &scale, &color);
}
