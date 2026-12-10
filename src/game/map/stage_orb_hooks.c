#include "common.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/sound.h"
#include "sdk/string.h"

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
            if (index != 0 && D_00210BB0[0].magic_id != 0) {
                func_0012A1A0(timer, D_00210BB0[index].pos, D_00210BB0[0].pos);
            }

            if (index != 1 && D_00210BB0[1].magic_id != 0) {
                func_0012A1A0(orb->unk_30, D_00210BB0[index].pos, D_00210BB0[1].pos);
            }

            if (index != 2 && D_00210BB0[2].magic_id != 0) {
                func_0012A1A0(orb->unk_30, D_00210BB0[index].pos, D_00210BB0[2].pos);
            }
        } else {
            if (index != 3 && D_00210BB0[3].magic_id != 0) {
                func_0012A1A0(timer, D_00210BB0[index].pos, D_00210BB0[3].pos);
            }

            if (index != 4 && D_00210BB0[4].magic_id != 0) {
                func_0012A1A0(orb->unk_30, D_00210BB0[index].pos, D_00210BB0[4].pos);
            }

            if (index != 5 && D_00210BB0[5].magic_id != 0) {
                func_0012A1A0(orb->unk_30, D_00210BB0[index].pos, D_00210BB0[5].pos);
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
            Particle_Spawn(0x21, 0x30, D_00210BB0[index].pos, vel, scale, color);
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
