#include "common.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"

void func_00127E28(EffectOrbSlot *orb, s32 index) {
    f32 pos[4];
    f32 vel[4];
    f32 scale[4];
    f32 color[4];
    f32 size;
    f32 life;
    s32 timer;
    s32 i;

    if (orb->unk_30 < 60) {
        size = orb->unk_30 / 60.0f;
    } else {
        size = 1.0f;
    }

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    scale[3] = 1.0f;
    vel[3] = 1.0f;
    scale[0] = size;
    scale[1] = size;
    scale[2] = size;
    memset(color, 0, sizeof(color));
    color[3] = 128.0f;
    if (orb->unk_30 < 300) {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        menu_spell_get_palette_color(color, (s8)magic_info_table[orb->magic_id].unk_00, size);
        Vector_Copy(pos, orb->pos);
        pos[2] -= 16.0f;
        Particle_Spawn(0x22, 9, pos, vel, scale, color);
    }

    timer = orb->unk_30;
    if (timer >= 120 && timer < 240) {
        orb->pos[1] -= 0.1;
    } else if (timer == 300) {
        sound_ops_a_play_se_simple(0xBF2, 0x3C007F);
        orb->scale[0] = orb->scale[1] = orb->scale[2] = 0.0f;
        for (i = 0; i < 8; i++) {
            effect_particle_params.life = 60;
            effect_particle_params.fade = 30;
            effect_particle_params.unk_08 = 0;
            effect_particle_params.unk_0C = 0;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.unk_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 1.0f;
            vel[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.7853982f + 0.7853982f;
            vel[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
            vel[1] -= PI < vel[1] ? TWO_PI : (vel[1] < -PI ? -TWO_PI : 0.0f);
            scale[2] = 0.25f;
            scale[1] = 0.25f;
            scale[0] = 0.25f;
            menu_spell_get_palette_color(color, (s8)magic_info_table[orb->magic_id].unk_00, 1.0f);
            life = effect_particle_params.life;
            effect_particle_extra.unk_10 = scale[0] / life;
            effect_particle_extra.color[0] = color[0] / life;
            effect_particle_extra.color[1] = color[1] / life;
            effect_particle_extra.color[2] = color[2] / life;
            Particle_Spawn(0x11, 0x21, orb->pos, vel, scale, color);
        }

        effect_particle_params.fade = orb->magic_id;
        effect_particle_params.ctrl = 0;
        scale[0] = scale[1] = scale[2] = (f32)(s8)magic_info_table[orb->magic_id].level * 0.5;
        for (i = 0; i < 16 - (s8)magic_info_table[orb->magic_id].level * 2; i++) {
            Particle_Spawn(0x21, 0x2F, orb->pos, orb->unk_10, scale, color);
        }

        effect_particle_params.life = 60;
        effect_particle_params.fade = 30;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(color, (s8)magic_info_table[orb->magic_id].unk_00, 0.5f);
        menu_spell_get_palette_color(
                effect_particle_extra.color, (s8)magic_info_table[orb->magic_id].unk_00, 1.0f);
        vel[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * PI + -HALF_PI;
        vel[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        vel[2] = 0.0f;
        scale[1] = 4.0f;
        scale[0] = 0.0f;
        Particle_Spawn(0x17, 0x12, orb->pos, vel, scale, color);
        effect_particle_params.ctrl = 0;
        scale[0] = 0.0f;
        scale[1] = 6.0f;
        Particle_Spawn(0x17, 0x12, orb->pos, vel, scale, color);
    } else if (timer == 670) {
        D_01ADE480[index] = sound_ops_a_play_se_loop(0xBF3, 0x3C0028);
    } else if (timer == 1000) {
        Sound_StopOrFadeSeSlot(D_01ADE480[index], 1);
        D_01ADE480[index] = 0;
        Sound_StopOrFadeSeSlot(D_01ADE480[10], 1);
        D_01ADE480[10] = 0;
        sound_ops_a_play_se_simple(0xBF1, 0x3C007F);
    } else if (timer == 1346) {
        D_002103C0[0] = 1;
    }
}

void func_00128478(EffectOrbSlot *orb, s32 index) {
    f32 pos[4];
    f32 vel[4];
    f32 scale[4];
    f32 color[4];
    f32 size;
    u32 phase;
    s32 timer;
    f32 shrink;

    memset(pos, 0, sizeof(pos));
    size = 1.0f;
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    memset(color, 0, sizeof(color));
    color[3] = 128.0f;
    if (orb->unk_30 < 600) {
        if (orb->unk_30 < 60) {
            size = orb->unk_30 / 60.0f;
        } else if (orb->unk_30 >= 60 && orb->unk_30 < 300) {
        } else if (orb->unk_30 >= 300 && orb->unk_30 < 600) {
            size = (orb->unk_30 - 300) / 300.0f + 1.0f;
        } else {
            size = 2.0f;
        }

        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
                0.0f;
        menu_spell_get_palette_color(color, (s8)magic_info_table[orb->magic_id].unk_00, size);
        Vector_Copy(pos, orb->pos);
        scale[2] = size;
        scale[1] = size;
        scale[0] = size;
        pos[2] -= 16.0f;
        phase = (game_frame_counter + index * 20) % 120;
        vel[2] = phase / 120.0f * TWO_PI + -PI;
        Particle_Spawn(0x21, 9, pos, vel, scale, color);
    }

    timer = orb->unk_30;
    if (timer >= 120 && timer < 240) {
        orb->pos[1] -= 0.1f;
    } else if (timer >= 300 && timer < 600) {
        if (index < 3) {
            if (index != 0 && forge_orb_storage[0].magic_id != 0) {
                func_0012A1A0(timer, forge_orb_storage[index].pos, forge_orb_storage[0].pos);
            }

            if (index != 1 && forge_orb_storage[1].magic_id != 0) {
                func_0012A1A0(orb->unk_30, forge_orb_storage[index].pos, forge_orb_storage[1].pos);
            }

            if (index != 2 && forge_orb_storage[2].magic_id != 0) {
                func_0012A1A0(orb->unk_30, forge_orb_storage[index].pos, forge_orb_storage[2].pos);
            }
        } else {
            if (index != 3 && forge_orb_storage[3].magic_id != 0) {
                func_0012A1A0(timer, forge_orb_storage[index].pos, forge_orb_storage[3].pos);
            }

            if (index != 4 && forge_orb_storage[4].magic_id != 0) {
                func_0012A1A0(orb->unk_30, forge_orb_storage[index].pos, forge_orb_storage[4].pos);
            }

            if (index != 5 && forge_orb_storage[5].magic_id != 0) {
                func_0012A1A0(orb->unk_30, forge_orb_storage[index].pos, forge_orb_storage[5].pos);
            }
        }

        shrink = orb->scale[2] - 0.0011333333f;
        orb->scale[2] = shrink;
        orb->scale[1] = shrink;
        orb->scale[0] = shrink;
    } else {
        if (timer == 600) {
            effect_particle_params.fade = index;
            effect_particle_params.ctrl = 0;
            menu_spell_get_palette_color(color, (s8)magic_info_table[orb->magic_id].unk_00, 2.0f);
            scale[2] = 2.0f;
            scale[1] = 2.0f;
            scale[0] = 2.0f;
            Particle_Spawn(0x21, 0x30, forge_orb_storage[index].pos, vel, scale, color);
        } else if (timer == 772) {
            D_01ADE480[index] = sound_ops_a_play_se_loop(0xBF0, 0x3C0028);
        } else if (timer == 1000) {
            Sound_StopOrFadeSeSlot(D_01ADE480[index], 1);
            D_01ADE480[index] = 0;
            Sound_StopOrFadeSeSlot(D_01ADE480[10], 1);
            D_01ADE480[10] = 0;
            sound_ops_a_play_se_simple(0xBF1, 0x3C007F);
        } else if (timer == 1346) {
            D_002103C0[0] = 1;
        }
    }
}
