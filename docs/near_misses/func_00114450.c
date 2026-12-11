/*
 * func_00114450 (0x114450): exact, blocked by rule.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
/* func_00114450: exact (25 instructions) only with the fall-off end: retail returns the slt
   value when no track matches. Lint blocks a value-returning function without a return. */
s32 func_00114450(s32 entity, s32 part) {
    ModelInstance *model = (ModelInstance *)entity;
    s32 i;

    if (model->render_flags & 1) {
        for (i = 0; i < model->part_count; i++) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == part) {
                return i;
            }
        }
    } else {
        return part;
    }
}
