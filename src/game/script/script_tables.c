#include "common.h"
#include "actor.h"
#include "game/script.h"

/* The script variable tables that point at the stage model arrays. */

void Script_BindModelTables(void) {
    script_var_tables[1] = stage_model_slots;
    script_var_tables[2] = stage_prop_model_slots;
    script_var_tables[3] = stage_actor_model_slots;
    script_var_tables[4] = stage_item_model_slots;
}
