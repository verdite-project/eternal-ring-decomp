/* Colossus bone effect spawn and position update (0x00144100 - 0x001441AB). */
#include "common.h"
#include "map/map_w47_j.h"
#include "actor.h"
#include "game/math.h"
#include "game/entity.h"

void map_w47_j_colossus_update_bone_fx(
        ModelInstance *actor, Spell **fx_slot, s32 bone_index, f32 *offset) {
    f32 local_pos[4];
    Spell *fx_handle;
    Particle *effect;

    fx_handle = *fx_slot;
    if (fx_handle == NULL) {
        effect_particle_params.fade = 0x1B;
        fx_handle = entity_spawn_effect_simple(0x2B, actor->pos, actor->rot);
        if (fx_handle == NULL) {
            return;
        }

        *fx_slot = fx_handle;
    }

    effect = SPELL_AS(fx_handle, SpellEffectState)->effect;
    Vector_ApplyMatrix(local_pos, actor->bones[bone_index].mat, offset);
    Vector_Add(effect->pos, local_pos, actor->bones[bone_index].mat[3]);
}
