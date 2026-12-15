#include "common.h"
#include "entity/entity_act_a.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/entity.h"

void entity_act_a_shift_vram_large(void) {
    GsVram_ShiftDown(0x2F40, 0x100, 0x100, 0x13, 8);
}
