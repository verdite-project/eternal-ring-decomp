/* Matrix to Euler angles, forwarding to Matrix_ToEulerYZX. */
#include "entity/entity_ops.h"
#include "game/entity.h"

void entity_get_target_vec(f32 *out, sceVu0FMATRIX mat) {
    Matrix_ToEulerYZX(out, mat);
}
