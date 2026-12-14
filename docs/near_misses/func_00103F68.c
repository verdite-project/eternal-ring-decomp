/*
 * func_00103F68 (0x103F68): near 33 off on an opcode-aligned diff (90 against 87
 * instructions). Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Builds against the tree headers.
 */
#include "common.h"
#include "actor.h"
#include "game/gfx.h"

extern s32 D_0035B8E4;
typedef struct { u8 pad[0xD4]; ModelPartDef *cur_part_def; } SprT;
#define SPR ((SprT *)0x70000000)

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
    ModelOmdCursor cursor;

    (void)unused;
    if (D_0035B8E4 != 0) {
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
        cursor.strip = def->strips;
        *&SPR->cur_part_def = def;
        n = def->strip_count;
        do {
            strip = cursor.strip;
            strip->tex0.tbp0 += tbp_step;
            strip->tex0.cbp += cbp_step;
            n--;
            cursor.strip++;
            cursor.byte += strip->tri_count * 0x20;
        } while (n != 0);
    }
}
