#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

s32 SeekSpell_HoverAroundCaster(Spell *spell) {
    f32 target_pos[4];
    f32 rot[4]; /* set up like the other two vectors but never read */
    f32 center_pos[4];
    ActorCtrl *owner;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 horiz;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(center_pos, 0, sizeof(center_pos));
    center_pos[3] = 1.0f;
    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    switch ((spell->flags & 0x300) >> 8) {
    case 1:
        Vector_Copy(center_pos, game_camera.pos);
        break;
    case 2:
        owner = spell->owner;
        if (owner == NULL || (owner->motion.fields.flags & 0x80)) {
            return -1;
        }

        Vector_Copy(center_pos, owner->actor->pos);
        break;
    }

    horiz = sin_cos_table[pitch_idx + 0x400] * 384.0f;
    target_pos[0] = center_pos[0] - horiz * sin_cos_table[yaw_idx];
    target_pos[1] = center_pos[1] - sin_cos_table[pitch_idx] * 384.0f;
    target_pos[2] = center_pos[2] - horiz * sin_cos_table[yaw_idx + 0x400];
    spell->pos[0] += (target_pos[0] - spell->pos[0]) * 0.05f;
    spell->pos[1] += (target_pos[1] - spell->pos[1]) * 0.05f;
    spell->pos[2] += (target_pos[2] - spell->pos[2]) * 0.05f;
    spell->rot[0] += sin_cos_table[(spell->timer & 0x3F) << 6] * 0.005;
    spell->rot[1] += sin_cos_table[(spell->timer & 0x7F) << 5] * 0.005;

    return 0;
}

void SeekSpell_EmitGlow(Spell *spell) {
    f32 pos[4]; /* set up like rot but never read */
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 grow;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = D_00356020;
    color = D_00356030;
    rot[3] = 1.0f;
    if (spell->timer < 0x3C) {
        grow = spell->timer / 60.0f;
    } else {
        grow = 1.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = grow * 0.4f;
    Particle_Spawn(0x62, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    PARTICLE_CTRL_BITS(&effect_particle_params)->top |= 3;
    Particle_Spawn(0x63, 0x11, spell->pos, spell->rot, scale.vec, color.vec);
}

s32 SeekSpell_TrackTarget(Spell *spell) {
    Spell *target;
    f32 *target_pos;
    f32 dist;

    target = SPELL_AS(spell, SpellTargetSpell)->target_spell;
    if (target == NULL) {
        return 1;
    }

    if (target->active == 0) {
        SPELL_AS(spell, SpellTargetSpell)->target_spell = NULL;

        return 1;
    }

    target_pos = target->pos;
    Effect_TurnToward(spell->pos, spell->rot, target_pos, spell->meta->turn_rate);
    if (!(Vec_Distance3D(spell->pos, target_pos) > 96.0)) {
        return 2;
    }

    dist = Vec_Distance3D(game_camera.pos, target_pos);
    if (spell->meta->range < dist) {
        SPELL_AS(spell, SpellTargetSpell)->target_spell = NULL;

        return 1;
    }

    return 0;
}
