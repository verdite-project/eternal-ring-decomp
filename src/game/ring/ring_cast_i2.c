/* Ring cast spell A update and seek helpers (0x001AB540 - 0x001AB6C8). */
#include "common.h"
#include "ring/ring_cast_i.h"
#include "game/sound.h"
#include "game/ui.h"
#include "actor.h"
#include "game/item.h"
#include "game/ring.h"

void ring_cast_i_spell_a_update(Spell *spell) {
    D_0034C720[spell->state](spell);
    if (spell->timer == 0x258) {
        sound_ops_a_play_se_3d(0x1FE, 0x3C006C, spell->pos, 2560.0f);
    }
}

void ring_cast_i_spell_a_seek(Spell *spell) {
    f32 dist;
    void *prev_target;
    u32 mode;
    ActorCtrl *owner;

    prev_target = SPELL_AS(spell, SpellTargetAny)->target_any;
    mode = (spell->flags & 0x300) >> 8;
    if (SeekSpell_HoverAroundCaster(spell) != 0) {
        spell->active = 0;

        return;
    }

    SeekSpell_EmitGlow(spell);
    switch (mode) {
    case 1:
        SPELL_AS(spell, SpellTargetAny)->target_any =
                Spell_FindNearestOfTeam(spell, game_camera.pos, 2, &dist);
        break;
    case 2:
        owner = spell->owner;
        if (owner == NULL || (owner->motion.fields.flags & 0x80)) {
            spell->active = 0;

            return;
        }

        SPELL_AS(spell, SpellTargetAny)->target_any =
                Spell_FindNearestOfTeam(spell, owner->actor->pos, 1, &dist);
        break;
    }

    if (dist < spell->meta->range && prev_target != NULL) {
        spell->state = 1;
        SPELL_WORK(spell, SpellWorkSlot)->unk_24 = spell->timer;
        spell->timer = 0x3C;
        sound_ops_a_play_se_3d(0x1FE, 0x46007F, spell->pos, 2560.0f);
    }
}
