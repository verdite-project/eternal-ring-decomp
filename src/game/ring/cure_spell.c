#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/sound.h"

void CureSpell_Update(Spell *spell) {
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
    /* retail sets up these spawn vectors and never uses them */
    (void)scale;
    (void)color;
    if (spell->timer == 0x6E) {
        CureSpell_SpawnGlow();
    }

    if (spell->timer == 0x50) {
        CureSpell_SpawnRings();
        sound_ops_a_play_se_simple(0x213, 0x3C006C);
        sound_ops_a_play_se_simple(0x214, 0x3C006C);
    }

    if (spell->timer < 0x50) {
        CureSpell_Flash(spell);
    }

    if (spell->timer == 0x3C) {
        game_work_state.status_timers[0] = 0;
    }
}

void CureSpell_SpawnGlow(void) {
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
    scale.vec[1] = 0.25f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
    pos[3] = 0.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x1C;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 2;
    scale.vec[0] = 0.25f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 = -4;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 0;
    pos[0] = 32768.0f;
    pos[1] = 30976.0f;
    pos[2] = 16777200.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 = 0x6007C8059D30B140ULL;
    effect_particle_extra.unk_00 = 0.5f;
    effect_particle_extra.unk_04 = 0.5f;
    effect_particle_extra.unk_08 = 0.749999f;
    effect_particle_extra.unk_0C = 0.999999f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    Particle_Spawn(0x69, 0x35, pos, rot, &scale, &color);
}

void CureSpell_SpawnRings(void) {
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
    scale.vec[0] = 0.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 = 0;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
    pos[0] = 32768.0f;
    pos[3] = 0.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x3C;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 0x1E;
    scale.vec[1] = 4.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 0;
    pos[1] = 32768.0f;
    pos[2] = 16777200.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 = 0x6007E105DD40B5A0ULL;
    effect_particle_extra.unk_00 = 1e-06f;
    effect_particle_extra.unk_04 = 1e-06f;
    effect_particle_extra.unk_08 = 0.999999f;
    effect_particle_extra.unk_0C = 0.999999f;
    menu_spell_get_palette_color(color.vec, 3, 0.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.5f);
    Particle_Spawn(0x2A, 0x35, pos, rot, &scale, &color);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 8.0f;
    menu_spell_get_palette_color(color.vec, 3, 0.35f);
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.35f);
    Particle_Spawn(0x2A, 0x35, pos, rot, &scale, &color);
    scale.vec[0] = 0.0f;
    scale.vec[1] = 10.0f;
    menu_spell_get_palette_color(color.vec, 3, 0.2f);
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.2f);
    Particle_Spawn(0x2A, 0x35, pos, rot, &scale, &color);
}

void CureSpell_Flash(Spell *spell) {
    Vec4 color = D_00355D10;
    f32 alpha;

    if (spell->timer >= 0x40 && spell->timer <= 0x50) {
        alpha = (f32)(0x50 - spell->timer) * 0.0625f;
        color.vec[0] = 0.0f;
        color.vec[1] = 24.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer < 0x40) {
        alpha = (f32)spell->timer * 0.015625f;
        color.vec[0] = 0.0f;
        color.vec[1] = 24.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }
}
