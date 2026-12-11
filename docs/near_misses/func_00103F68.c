/*
 * func_00103F68 (0x103F68): near 56.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00103F68.headers.diff.
 */
void func_00103F68(ModelInstance *model) {
    u8 unused[0x20];
    s32 tbp_step;
    s32 cbp_step;
    s32 i;
    s32 part;
    u16 idx;
    s32 n;
    ModelPartDef *def;
    ModelStripHeader *strip;

    (void)unused;
    if (tex_slot_upper_bank != 0) {
        if (model->tex_bank_shifted == 0) {
            tbp_step = 0x100;
            model->tex_bank_shifted = 1;
            cbp_step = 0x20;
        } else {
            tbp_step = 0;
            cbp_step = 0;
        }
    } else if (model->tex_bank_shifted != 0) {
        tbp_step = -0x100;
        cbp_step = -0x20;
        model->tex_bank_shifted = 0;
    } else {
        tbp_step = 0;
        cbp_step = 0;
    }
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            idx = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            if (idx == 0xFFFF) {
                continue;
            }
            part = idx;
        } else {
            part = i;
        }
        def = &model->part_defs[part];
        strip = def->strips;
        spr_cur_part_def = def;
        n = def->strip_count;
        do {
            strip->tex0.tbp0 += tbp_step;
            strip->tex0.cbp += cbp_step;
            n--;
            strip = strip + 1 + strip->tri_count;
        } while (n != 0);
    }
}
