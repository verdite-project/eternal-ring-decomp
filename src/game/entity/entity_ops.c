/* Entity target vector accessor. */
#include "entity/entity_ops.h"
#include "game/entity.h"

// match: tail-call wrapper omits second register so only $a0 is touched

void entity_get_target_vec(f32 *out) {
    func_0012EEB0(out);
}
