/*
 * func_0015FD28 (0x15FD28): near 142 of 350.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

INCLUDE_ASM(func_0015F958);
void func_0015FD28(Particle *particle) {
    ParticleWorkOrb *orb;
    /* set up and never read, as in retail */
    f32 left[4];
    /* set up and never read, as in retail */
    f32 right[4];
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 palette;
    f32 size;
    f32 shade;

    orb = PARTICLE_WORK(particle, ParticleWorkOrb);
    left[0] = -80.0f;
    left[1] = -290.45f;
    left[2] = 275.668f;
    left[3] = 1.0f;
    right[0] = 80.0f;
    right[1] = -290.45f;
    right[2] = 275.668f;
    right[3] = 1.0f;
    pos[0] = 0.0f;
    pos[1] = -165.45f;
    pos[2] = 275.668f;
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00354D80;
    color = D_00354D70;
    if (particle->timer - 121 < 179) {
        func_00163368(D_00210BB0[orb->slot].pos, pos);
        if (particle->timer < 270) {
            D_00210BB0[orb->slot].pos[0] +=
                    (pos[0] - D_00210BB0[orb->slot].pos[0]) / (f32)(particle->timer - 120);
            D_00210BB0[orb->slot].pos[1] +=
                    (pos[1] - D_00210BB0[orb->slot].pos[1]) / (f32)(particle->timer - 120);
            D_00210BB0[orb->slot].pos[2] +=
                    (pos[2] - D_00210BB0[orb->slot].pos[2]) / (f32)(particle->timer - 120);
        }
    }

    if (particle->timer == orb->slot * 4 + 90 || particle->timer == orb->slot * 8 + 80) {
        palette = rand() % 6;
        effect_particle_params.life = particle->timer;
        effect_particle_params.fade = 10;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 0.6f;
        rot[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        effect_particle_extra.unk_04 = 0.05f;
        effect_particle_extra.unk_10 = PI / 64.0f;
        menu_spell_get_palette_color(color.vec, palette, 1.0f);
        menu_spell_get_palette_color(effect_particle_extra.color,
                (s8)magic_info_table[D_00210BB0[orb->slot].magic_id * 0x80], 1.5f);
        scale.vec[0] = 0.75f;
        scale.vec[2] = 0.75f;
        func_00158AD8(0x21, 0xF, pos, rot, &scale, &color);
    }

    if (particle->timer < 80) {
        effect_particle_params.fade = 0;
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        size = (f32)((f64)(f32)((80 - particle->timer) * (80 - particle->timer)) * 0.005);
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        shade = (f32)(80 - particle->timer) / 80.0f * 255.0f;
        color.vec[2] = shade;
        color.vec[1] = shade;
        color.vec[0] = shade;
        func_00158AD8(0x22, 9, pos, rot, &scale, &color);
    }

    if (particle->timer < 60) {
        effect_particle_params.fade = 0;
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        size = (f32)((f64)(f32)((60 - particle->timer) * (60 - particle->timer)) * 0.01);
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        shade = (f32)(60 - particle->timer) / 60.0f * 255.0f;
        color.vec[2] = shade;
        color.vec[1] = shade;
        color.vec[0] = shade;
        func_00158AD8(0x22, 9, pos, rot, &scale, &color);
    }
}
