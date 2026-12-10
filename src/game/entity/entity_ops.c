/* Matrix to Euler angles, forwarding to func_0012EEB0. */
#include "entity/entity_ops.h"
#include "game/entity.h"

void entity_get_target_vec(f32 *out, sceVu0FMATRIX mat) {
    func_0012EEB0(out, mat);
}
