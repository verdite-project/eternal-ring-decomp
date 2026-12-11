/*
 * func_00103CD8 (0x103CD8): near 48 of 49.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00103CD8.headers.diff.
 */
u8 *func_00103CD8(u8 *data, ModelInstance *model) {
    ModelOmdCursor cursor;
    ModelStripHeader *strip;
    ModelPartDef *part;
    s32 count;
    s32 i;
    s32 strips;

    cursor.byte = data + 8;
    model->mesh_count = model->part_count = cursor.parts->part_count;
    count = model->part_count;
    cursor.parts++;
    model->part_defs = cursor.part;
    cursor.part += count;
    for (i = 0; i < count; i++) {
        part = &model->part_defs[i];
        part->strips = cursor.strip;
        if (part->strip_count != 0) {
            strips = model->part_defs[i].strip_count;
            do {
                strip = cursor.strip;
                strips--;
                cursor.strip++;
                cursor.byte += strip->tri_count * 0x20;
            } while (strips != 0);
        }
        part->verts = cursor.vec;
        cursor.vec += part->vert_count;
        part->norms = cursor.quad;
        cursor.quad += part->norm_count;
    }
    model->op2_extra = cursor.link;
    model->render_flags |= 0x4000;
    return (cursor.link + model->part_count)->pad_00;
}
