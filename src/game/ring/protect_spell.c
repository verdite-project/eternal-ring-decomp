#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/item.h"

void ProtectSpell_Init(Spell *spell) {
    Spell *preset;
    PlayerRenderWork *render_work;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x214, 0x370050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        render_work = &player_render_work;
        render_work->aura_timers[AURA_PROTECT] = 1740;
        spell->timer = 2;
        preset->active = 0;

        return;
    }

    player_render_work.aura_timers[AURA_PROTECT] = 1800;
    spell->timer = 2;
    spell->active_flag = 0;
}

void ProtectSpell_Update(Spell *spell) {
    Vec4 color;
    PlayerRenderWork *render_work;
    f32 alpha;

    render_work = &player_render_work;
    color = D_00355D10;
    if (render_work->aura_timers[AURA_PROTECT] >= 1740) {
        color.vec[0] = 8.0f;
        color.vec[1] = 8.0f;
        color.vec[2] = 4.0f;
        effect_w33_c_spawn_camera_flash(
                color.vec, (f32)(1800 - render_work->aura_timers[AURA_PROTECT]) / 60.0f);
    }

    if (render_work->aura_timers[AURA_PROTECT] < 60) {
        alpha = (f32)spell->timer / 60.0f;
        color.vec[0] = 8.0f;
        color.vec[1] = 8.0f;
        color.vec[2] = 4.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (((game_frame_counter + 16) & 0x1F) == 0) {
        ProtectSpell_SpawnSprite();
    }

    if (player_render_work.aura_timers[AURA_PROTECT] > 0) {
        spell->timer = 2;
    }
}

void ProtectSpell_SpawnSprite(void) {
    f32 pos[4];
    f32 vel[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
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
    menu_spell_get_palette_color(color.vec, 1, 0.8f);
    menu_spell_get_palette_color(effect_particle_extra.color, 1, 0.8f);
    Particle_Spawn(0x69, 0x35, pos, vel, &scale, &color);
}
