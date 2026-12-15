#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/effect.h"

void Spell_UpdateAll(void) {
    ActorCtrl *ctrl;
    Spell *spell;
    u16 actor_flags;
    s32 slot_count;
    s32 i;

    effect_w33_c_copy_camera_ground_pos();
    spell_target_count = 0;
    ctrl = active_actor_slots;
    slot_count = stage_control->active_slots;
    for (i = 0; i < slot_count; i++, ctrl++) {
        if (ctrl->active != 0 && ctrl->entity_id != 0 && ctrl->health > 0 &&
                !(ctrl->motion.fields.flags & 0x80)) {
            actor_flags = ctrl->actor->flags;
            /* The second read keeps the two flag tests separate. */
            if (!(actor_flags & 2) && !(ctrl->actor->flags & 1)) {
                spell_target_actors[spell_target_count++] = ctrl;
            }
        }
    }

    spell = menu_spell_slots;
    for (i = 0; i < 512; i++, spell++) {
        if (spell->active != 0) {
            spell_update_handlers[spell->spell_id](spell);
            if (--spell->timer == 0) {
                spell->active = 0;
            }
        }
    }
}
