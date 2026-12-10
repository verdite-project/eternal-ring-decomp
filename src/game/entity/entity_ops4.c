/* Entity fixed-slot SFX and voice allocation helpers. */
#include "entity/entity_ops.h"
#include "game/item.h"
#include "game/sound.h"
#include "actor.h"

/* retail calls it without a prototype */
extern s32 sound_ops_a_play_se_3d_loop();

s32 entity_play_sfx_1c4(ActorCtrl *slot) {
    return sound_ops_a_play_se_3d(((EntityActorData *)slot->actor->data)->sfx_ids[0x10],
            (ACTOR_AUX(slot, ActorAuxSfx)->sfx_params[0][1] << 0x10) |
                    ACTOR_AUX(slot, ActorAuxSfx)->sfx_params[0][0],
            slot->actor->pos, 2500.0f);
}

s32 entity_play_sfx_1c6(ActorCtrl *slot) {
    return sound_ops_a_play_se_3d(((EntityActorData *)slot->actor->data)->sfx_ids[0x11],
            (ACTOR_AUX(slot, ActorAuxSfx)->sfx_params[1][1] << 0x10) |
                    ACTOR_AUX(slot, ActorAuxSfx)->sfx_params[1][0],
            slot->actor->pos, 2500.0f);
}

u8 entity_alloc_voice(ActorCtrl *slot, s32 index, s32 param_a, s32 param_b) {
    if (slot->voice_id >= 0x50U) {
        slot->voice_id = sound_ops_a_play_se_3d_loop(
                ((EntityActorData *)slot->actor->data)->sfx_ids[index + 0x10], param_a, param_b);
    }

    return slot->voice_id;
}

void entity_free_voice(ActorCtrl *slot, s32 stop_flag) {
    if (slot->voice_id < 0x50U) {
        Sound_StopOrFadeSeSlot(slot->voice_id, stop_flag != 0);
        slot->voice_id = 0x50U;
    }
}
