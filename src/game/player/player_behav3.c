/* Player/unit flyer behavior: state dispatch helper. */
#include "common.h"
#include "player/player_behav.h"
#include "actor.h"

// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void collision_w46_c_flyer_chase(PlayerBehavCtrl *ctrl, ModelInstance *target);

void player_flyer_dispatch(PlayerBehavCtrl *ctrl) {
    entity_w41_b_set_band_step_handler(ctrl, player_flyer_hover_attack, collision_w46_c_flyer_chase,
            collision_w46_c_flyer_chase, collision_w46_c_flyer_chase, player_flyer_return_anchor);
}
