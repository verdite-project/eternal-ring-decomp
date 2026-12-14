#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/ui.h"

u8 *func_001589C0(u8 *data) {
    volatile u8 reserved[0x80]; /* never used; retail's frame has room for it */
    u8 *tex;
    void *buf;
    void *list;
    ModelPackHeader *header;
    ModelPackEntry *entry;
    s32 i;
    s32 count;

    (void)reserved;
    buf = data;
    CdArchive_ReadEntry(1, buf, 0, 1);
    header = buf;
    tex = data + header->tex_offset;
    data += sizeof(ModelPackHeader);
    list = data;
    entry = list;
    count = header->count;
    data += count * sizeof(ModelPackEntry);
    for (i = 0; i < header->count; i++) {
        if (entry[i].kind != 0) {
            data = ModelAnim_BindClipToNewBank(
                    Model_ParseOp2(data, &entity_model_slots[entry[i].slot]),
                    &entity_model_slots[entry[i].slot], &tex);
        } else {
            data = Model_ParseTp2ToArena(data, &entity_model_slots[entry[i].slot], &tex);
        }
    }

    tex_table_base_ptr = data;
    Texture_UploadTable(data, 1);

    return tex;
}
