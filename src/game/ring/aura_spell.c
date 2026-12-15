#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game_work.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/item.h"
#include "include_asm.h"

void AuraSpell_Init(Spell *spell) {
    Spell *preset;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x206, 0x360050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        player_render_work.aura_timers[AURA_ORBITER] = 570;
        spell->timer = 2;
        preset->active = 0;

        return;
    }

    player_render_work.aura_timers[AURA_ORBITER] = 600;
    spell->timer = 2;
    spell->state = 0;
}

INCLUDE_ASM(func_0019B6D0);

void AuraSpell_SpawnGlow(Spell *spell, f32 angle, f32 alpha) {
    f32 pos[4];
    f32 vel[4];
    s32 idx;

    (void)spell;
    idx = (s32)(angle * 4096.0f / TWO_PI) & 0xFFF;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    {
        Vec4 scale = { { 0.5f, 0.8f, 0.75f, 1.0f } };
        f32 color[4] = { 32.0f, 32.0f, 32.0f, alpha * 128.0f };

        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        pos[0] = game_camera.pos[0] - sin_cos_table[idx] * 96.0f;
        vel[1] = angle;
        pos[1] = player_render_work.eye_height_offset - player_render_work.height * 0.5f;
        pos[2] = game_camera.pos[2] - sin_cos_table[idx + 0x400] * 96.0f;
        Particle_Spawn(0x8C, 0xA, pos, vel, scale.vec, color);
    }
}

void AuraSpell_Hold(Spell *spell) {
    spell->timer = 2;
}

void AuraSpell_DoNothing(void) {}
