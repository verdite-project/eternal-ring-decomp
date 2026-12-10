/* Angle conversion and unit random value opcode handlers. */
#include "common.h"
#include "save/save_ui_a.h"
#include "sdk/stdlib.h"
#include "game/save.h"

f32 save_ui_a_deg_to_rad(f32 deg) {
    if (deg > 180.0f) {
        deg -= 360.0f;
    }

    return (deg * PI) / 180.0f;
}

void save_ui_a_set_random_unit(ScriptCmd *cmd) {
    /* retail called this without a prototype: the float goes over as a double */
    CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
            &cmd->args[0], (f32)(rand() & 0xFFFF) / 65535.0f);
    cmd->opcode = 0;
}
