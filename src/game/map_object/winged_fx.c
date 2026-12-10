#include "common.h"
#include "actor.h"
#include "entity/entity_ctrl.h"
#include "game/entity.h"
#include "game/map_object.h"
#include "game/math.h"

void WingedFlyer_UpdateFx(ActorCtrl *ctrl, ModelInstance *actor) {
    Spell *effect;
    /* never used: retail's frame holds one more vector, which also keeps the last call a jal */
    f32 frame_pad[4];

    (void)frame_pad;
    entity_w31_a_update_actor_matrices(actor);
    effect = ACTOR_WORK(ctrl, ActorWorkEffect)->effect;
    if (effect == NULL) {
        effect = entity_spawn_effect_simple(0x6C, actor->pos, actor->rot);
        if (effect == NULL) {
            return;
        }

        ACTOR_WORK(ctrl, ActorWorkEffect)->effect = effect;
    }

    Vector_Copy(SPELL_AS(effect, SpellEffectState)->effect->pos, actor->pos);
}
