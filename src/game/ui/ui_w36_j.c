/* Spell impact spawner and target alignment helpers (0x001B9E88 - 0x001BA037). */
#include "common.h"
#include "ui/ui_w36_j.h"
#include "actor.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/effect.h"
#include "game/item.h"

s32 ui_w36_j_spell_spawn_impact(Spell *spell) {
    Spell *spawned;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (Spell_CheckHits(spell, 2, 1.0f) != 0) {
        spawned =
                effect_w29_b_spawn_spell(0x10, spell->pos, spell->rot, spell->attack, spell->flags);
        spell->timer = 1;
        SPELL_DAMAGE(spawned) = SPELL_DAMAGE(spell);

        return 1;
    }

    return 0;
}

s32 ui_w36_j_spell_align_to_target(Spell *spell) {
    ActorCtrl *target;
    ModelInstance *actor;
    s32 pitch_idx;
    s32 yaw_idx;

    target = spell->owner;
    if (target == NULL) {
        return 1;
    }

    if (target->motion.fields.flags & 0x80) {
        return 1;
    }

    actor = target->actor;
    spell->timer = 0xC9;
    pitch_idx = (s32)((actor->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((actor->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] =
            actor->pos[0] - (sin_cos_table[pitch_idx + 0x400] * 192.0f * sin_cos_table[yaw_idx]);
    spell->pos[1] = (actor->pos[1] - (actor->height * 0.5f)) - (sin_cos_table[pitch_idx] * 192.0f);
    spell->pos[2] = actor->pos[2] -
                    (sin_cos_table[pitch_idx + 0x400] * 192.0f * sin_cos_table[yaw_idx + 0x400]);

    return 0;
}
