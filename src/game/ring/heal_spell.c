#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"

void HealSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    /* retail sets up these spawn vectors and never uses them */
    (void)scale;
    if (spell->timer >= 0x2C && spell->timer <= 0x3C) {
        alpha = (f32)(0x3C - spell->timer) * 0.0625f;
        color.vec[0] = color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer < 0x2C) {
        alpha = (f32)spell->timer / 44.0f;
        color.vec[0] = color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer == 0x3C) {
        player_add_hp(Spell_CalcHealPower(game_work_state.elem_power,
                              SPELL_AS(spell, SpellElemPower)->elem_power) *
                      32 / 10);
    }
}

void HealSpell_SpawnSprites(void) {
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
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 45;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 15;
        scale.vec[0] = (f32)((rand() & 0xFFFF) * (1.0f / 65536.0f)) + 0.25;
        scale.vec[1] = scale.vec[0] * 0.75;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 1;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 =
                scale.vec[0] * 16.0f;
        /* A random point on screen, in GS coordinates (12.4 fixed point). */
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
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 60;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 20;
        scale.vec[0] = (f32)((rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5 + 0.25;
        scale.vec[1] = scale.vec[0] * 0.75;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 1;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 =
                scale.vec[0] * 20.0f;
        pos[0] = (rand() % 640 + 1728) * 16;
        pos[1] = (rand() % 64 + 2272) * 16;
        pos[2] = 16777200.0f;
        pos[3] = 0.0f;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 =
                0x6007C8059D30B140ULL;
        effect_particle_extra.unk_08 = 0.749999f;
        effect_particle_extra.unk_0C = 0.999999f;
        effect_particle_extra.unk_00 = 0.5f;
        effect_particle_extra.unk_04 = 0.5f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        Particle_Spawn(0x59, 0x35, pos, rot, &scale, &color);
    }
}
