#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void BurstSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 alpha;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    /* Retail leaves alpha unset when the timer is past 32; taking its address stops clang from
     * tracking it and does not change the code. */
    (void)&alpha;
    scale = effect_scale_one_vec4;
    color = D_00355D10;
    if (spell->timer >= 0x10 && spell->timer <= 0x20) {
        alpha = (f32)(0x20 - spell->timer) * 0.0625f;
        color.vec[1] = 0.0f;
        color.vec[0] = 16.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    } else if (spell->timer < 0x10) {
        alpha = (f32)spell->timer * 0.0625f;
        color.vec[1] = 0.0f;
        color.vec[0] = 16.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[2] = alpha;
    scale.vec[1] = alpha;
    scale.vec[0] = alpha;
    menu_spell_get_palette_color(color.vec, 5, 1.0f);
    Particle_Spawn(0x22, 9, spell->pos, spell->rot, &scale, &color);
}

void BurstSpell_SpawnSprites(void) {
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
    for (i = 0; i < 16; i++) {
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x20;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 8;
        scale.vec[0] = (f32)((rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.75 + 0.25;
        scale.vec[1] = scale.vec[0] * 0.5;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 1;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 =
                scale.vec[0] * 18.0f;
        /* A random point on screen, in GS coordinates (12.4 fixed point). */
        pos[0] = (rand() % 640 + 1728) * 16;
        pos[1] = (rand() % 64 + 2272) * 16;
        pos[2] = 16777200.0f;
        pos[3] = 0.0f;
        PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 =
                0x6007C8059D30B140ULL;
        effect_particle_extra.unk_08 = 0.249999f;
        effect_particle_extra.unk_0C = 0.999999f;
        effect_particle_extra.unk_00 = 0.0f;
        effect_particle_extra.unk_04 = 0.5f;
        menu_spell_get_palette_color(color.vec, 5, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 0.5f);
        Particle_Spawn(0x69, 0x35, pos, rot, &scale, &color);
    }
}
