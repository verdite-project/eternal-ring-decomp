#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/sound.h"
#include "game/ring.h"

void SkySpell_Fall(Spell *spell) {
    f32 pos[4];
    f32 ground[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(ground, 0, sizeof(ground));
    ground[3] = 1.0f;
    scale = D_00355E00;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    func_0017C738(spell, 2, 1.0f);
    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    Particle_Spawn(0x75, 0xA, spell->pos, spell->rot, &scale, &color);
    func_001A1880(spell->pos);
    Vector_Copy(pos, spell->pos);
    pos[1] = SPELL_WORK(spell, SpellWorkSky)->origin_y;
    func_001A2528(pos, 60, 1.0f);
    Vector_Copy(ground, spell->pos);
    ring_cast_d_snap_pos_to_ground(ground);
    if (spell->pos[1] > ground[1]) {
        func_001A1B90(ground);
        ring_cast_d_spawn_ripple_rings(ground);
        ring_cast_d_spawn_shockwave_rings(ground);
        func_001A21B8(ground);
        sound_ops_a_play_se_3d(0x20D, 0x3C0080, spell->pos, 5120.0f);
        spell->timer = 90;
        SPELL_WORK(spell, SpellWorkSky)->struck_target = spell->target;
        spell->state = 2;
        spell->pos[1] = ground[1] + 100.0f;
    } else {
        spell->timer = 2;
    }
}

void SkySpell_Strike(Spell *spell) {
    f32 pos[4];
    f32 top[4];
    f32 bottom[4];
    Vec4 scale;
    Vec4 color;
    u32 timer;
    u32 steps;

    timer = spell->timer;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(top, 0, sizeof(top));
    top[3] = 1.0f;
    memset(bottom, 0, sizeof(bottom));
    bottom[3] = 1.0f;
    scale = D_00355E00;
    color = effect_color_128_vec4;
    if (spell->timer == 60 || spell->timer == 30) {
        Vector_Copy(top, spell->pos);
        Vector_Copy(bottom, spell->pos);
        bottom[1] -= 550.0f;
        player_w40_d_emit_beam_hit(spell, top, bottom);
        player_w40_d_emit_beam_hit(spell, bottom, top);
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
    Particle_Spawn(0x75, 0xA, spell->pos, spell->rot, &scale, &color);
    Vector_Copy(pos, spell->pos);
    pos[1] = SPELL_WORK(spell, SpellWorkSky)->origin_y;
    steps = timer;
    if (spell->timer >= 60) {
        steps = 60;
    }

    func_001A2528(pos, steps, 1.0f);
    if (spell->timer == 1) {
        spell->timer = 0x5D;
        spell->state = 3;
        spell->active_flag = 1;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
}

INCLUDE_ASM(func_00195318);
