/*
 * func_001589C0 (0x1589C0): near 4 of 70.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/ui.h"

u8 *func_001589C0(u8 *data) {
    volatile u8 reserved[0x80];
    u8 *tex;
    ModelPackHeader *header;
    ModelPackEntry *entry;
    s32 i;
    s32 count;
    ModelPackHeader *hp;

    (void)reserved;
    header = (ModelPackHeader *)data;
    func_001C16C0(1, header, 0, 1);
    tex = data + header->tex_offset;
    count = header->count;
    data += sizeof(ModelPackHeader);
    entry = (ModelPackEntry *)data;
    data += count * sizeof(ModelPackEntry);
    for (i = 0; i < header->count; i++) {
        if (entry[i].kind != 0) {
            data = func_001129B0(Model_ParseOp2(data, &entity_model_slots[entry[i].slot]),
                    &entity_model_slots[entry[i].slot], &tex);
        } else {
            data = Model_ParseTp2ToArena(data, &entity_model_slots[entry[i].slot], &tex);
        }
    }
    tex_table_base_ptr = data;
    Texture_UploadTable(data, 1);
    return tex;
}
