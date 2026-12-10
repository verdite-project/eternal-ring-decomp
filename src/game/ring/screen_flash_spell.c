#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"

void ScreenFlashSpell_Update(Spell *spell) {
    Vec4 color = D_00355D30;

    if (player_render_work.aura_timer_b >= 0x1A4) {
        effect_w33_c_spawn_camera_flash(
                color.vec, (f32)(0x1E0 - player_render_work.aura_timer_b) / 60.0f);
    } else if (player_render_work.aura_timer_b < 0x3C) {
        effect_w33_c_spawn_camera_flash(color.vec, (f32)player_render_work.aura_timer_b / 60.0f);
    } else {
        effect_w33_c_spawn_camera_flash(color.vec, 1.0f);
    }

    if ((game_frame_counter & 0x1F) == 0) {
        ScreenFlashSpell_SpawnSprite();
    }

    if (player_render_work.aura_timer_b != 0) {
        spell->timer = 2;
    }
}

void ScreenFlashSpell_SpawnSprite(void) {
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
    scale.vec[1] = 5.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_14 = 0;
    pos[3] = 0.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_08 = 0x36;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_0C = 2;
    scale.vec[0] = 5.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_10 = 0x10;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->unk_18 = 0;
    pos[0] = 32768.0f;
    pos[1] = 38144.0f;
    pos[2] = 16777200.0f;
    PARTICLE_PARAMS_AS(&effect_particle_params, ParticleParamsSprite)->tex0 = 0x6007D7059930B3F0ULL;
    effect_particle_extra.unk_00 = 0.001f;
    effect_particle_extra.unk_04 = 0.001f;
    effect_particle_extra.unk_08 = 0.999f;
    effect_particle_extra.unk_0C = 0.999f;
    menu_spell_get_palette_color(color.vec, 4, 0.8f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.8f);
    Particle_Spawn(0x69, 0x35, pos, rot, &scale, &color);
}
