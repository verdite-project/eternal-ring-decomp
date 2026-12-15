#include "common.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"

void Particle_GatherOrbGroups(Particle *particle) {
    ParticleWorkOrb *orb = PARTICLE_WORK(particle, ParticleWorkOrb);
    f32 height = -140.45 - (f32)(150 - particle->timer);
    s32 slot = orb->slot;
    EffectOrbSlot *self = &forge_orb_storage[slot];
    f32 left[4] = { -80.0f, height, 275.668f, 1.0f };
    f32 right[4] = { 80.0f, height, 275.668f, 1.0f };

    self->pos[1] -= 1.0f;
    if (slot < 3) {
        if (slot != 0 && forge_orb_storage[0].magic_id) {
            ForgeOrb_SpawnLink(self->pos, forge_orb_storage[0].pos);
        }

        if (orb->slot != 1 && forge_orb_storage[1].magic_id) {
            ForgeOrb_SpawnLink(forge_orb_storage[orb->slot].pos, forge_orb_storage[1].pos);
        }

        if (orb->slot != 2 && forge_orb_storage[2].magic_id) {
            ForgeOrb_SpawnLink(forge_orb_storage[orb->slot].pos, forge_orb_storage[2].pos);
        }

        if (particle->timer != 0) {
            /* Reusing one slot pointer collapses the separate coordinate updates. */
            {
                EffectOrbSlot *orbs = forge_orb_storage;
                f32 *position = orbs[orb->slot].pos;

                position[0] += (left[0] - position[0]) / (f32)particle->timer;
            }
            {
                EffectOrbSlot *orbs = forge_orb_storage;
                f32 *position = orbs[orb->slot].pos;

                position[1] += (left[1] - position[1]) / (f32)particle->timer;
            }
            {
                EffectOrbSlot *orbs = forge_orb_storage;
                f32 *position = orbs[orb->slot].pos;

                position[2] += (left[2] - position[2]) / (f32)particle->timer;
            }
        }
    } else {
        if (slot != 3 && forge_orb_storage[3].magic_id) {
            ForgeOrb_SpawnLink(self->pos, forge_orb_storage[3].pos);
        }

        if (orb->slot != 4 && forge_orb_storage[4].magic_id) {
            ForgeOrb_SpawnLink(forge_orb_storage[orb->slot].pos, forge_orb_storage[4].pos);
        }

        if (orb->slot != 5 && forge_orb_storage[5].magic_id) {
            ForgeOrb_SpawnLink(forge_orb_storage[orb->slot].pos, forge_orb_storage[5].pos);
        }

        if (particle->timer != 0) {
            /* Reusing one slot pointer collapses the separate coordinate updates. */
            {
                EffectOrbSlot *orbs = forge_orb_storage;
                f32 *position = orbs[orb->slot].pos;

                position[0] += (right[0] - position[0]) / (f32)particle->timer;
            }
            {
                EffectOrbSlot *orbs = forge_orb_storage;
                f32 *position = orbs[orb->slot].pos;

                position[1] += (right[1] - position[1]) / (f32)particle->timer;
            }
            {
                EffectOrbSlot *orbs = forge_orb_storage;
                f32 *position = orbs[orb->slot].pos;

                position[2] += (right[2] - position[2]) / (f32)particle->timer;
            }
        }
    }

    if (particle->timer == 1) {
        particle->duration = particle->timer;
        particle->timer = 330;
    }
}

void Particle_MergeOrbGroups(Particle *particle) {
    ParticleWorkOrb *orb;
    f32 depth = 275.668f;
    /* Retail still initializes both side positions in this phase. */
    f32 left[4] = { -80.0f, -290.45f, depth, 1.0f };
    f32 right[4] = { 80.0f, -290.45f, depth, 1.0f };
    f32 pos[4] = { 0.0f, -165.45f, depth, 1.0f };
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 palette;
    f32 size;
    f32 shade;
    u32 fade_frames;

    (void)left;
    (void)right;
    orb = PARTICLE_WORK(particle, ParticleWorkOrb);
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = particle_default_scale;
    color = particle_default_color;
    if (particle->timer - 121 < 179) {
        ForgeOrb_SpawnLink(forge_orb_storage[orb->slot].pos, pos);
        if (particle->timer < 270) {
            /* Each axis needs its own position pointer, as in the first phase. */
            {
                f32 *position = forge_orb_storage[orb->slot].pos;

                position[0] += (pos[0] - position[0]) / (f32)(particle->timer - 120);
            }
            {
                f32 *position = forge_orb_storage[orb->slot].pos;

                position[1] += (pos[1] - position[1]) / (f32)(particle->timer - 120);
            }
            {
                f32 *position = forge_orb_storage[orb->slot].pos;

                position[2] += (pos[2] - position[2]) / (f32)(particle->timer - 120);
            }
        }
    }

    if (particle->timer == orb->slot * 4 + 90U || particle->timer == orb->slot * 8 + 80U) {
        palette = rand() % 6;
        rot[2] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI + -PI;
        effect_particle_params.life = particle->timer;
        effect_particle_params.fade = 10;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_00 = 0.6f;
        effect_particle_extra.unk_04 = 0.05f;
        effect_particle_extra.unk_10 = PI / 64.0f;
        menu_spell_get_palette_color(color.vec, palette, 1.0f);
        menu_spell_get_palette_color(effect_particle_extra.color,
                (s8)magic_info_table[forge_orb_storage[orb->slot].magic_id].unk_00, 1.5f);
        scale.vec[2] = 0.75f;
        scale.vec[0] = 0.75f;
        Particle_Spawn(0x21, 0xF, pos, rot, &scale, &color);
    }

    if (particle->timer < 80) {
        effect_particle_params.fade = 0;
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        size = (f32)((80 - particle->timer) * (80 - particle->timer)) * 0.005;
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        fade_frames = 80;
        shade = (f32)(fade_frames - particle->timer) / 80.0f * 255.0f;
        color.vec[2] = shade;
        color.vec[1] = shade;
        color.vec[0] = shade;
        Particle_Spawn(0x22, 9, pos, rot, &scale, &color);
    }

    if (particle->timer < 60) {
        effect_particle_params.fade = 0;
        effect_particle_params.life = 1;
        effect_particle_params.ctrl = 0;
        size = (f32)((60 - particle->timer) * (60 - particle->timer)) * 0.01;
        scale.vec[2] = size;
        scale.vec[1] = size;
        scale.vec[0] = size;
        fade_frames = 60;
        shade = (f32)(fade_frames - particle->timer) / 60.0f * 255.0f;
        color.vec[2] = shade;
        color.vec[1] = shade;
        color.vec[0] = shade;
        Particle_Spawn(0x22, 9, pos, rot, &scale, &color);
    }
}
