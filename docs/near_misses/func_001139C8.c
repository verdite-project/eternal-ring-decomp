/*
 * func_001139C8 (0x1139C8): near 2 of 63.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
u8 *func_001139C8(u8 *arena, ModelInstance *model) {
    ModelPacketCursor p;
    u8 *start;
    s32 i;
    s32 j;
    s32 n;
    s32 size;
    u32 pad;

    p.byte = model->omd_packet_end;
    pad = (u32)arena & 0xF;
    if (pad != 0x10) {
        arena += 0x10 - pad;
    }
    model->alt_packet_end = arena;
    start = p.byte;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        for (j = 0; j < model->omd_slots[i].strip_count; j++) {
            n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
            p.head++;
            p.vert += n;
            p.byte += 0x10;
        }
    }
    p.byte += 0x10;
    size = p.byte - start;
    Memory_CopyWords(model->alt_packet_end, start, size / 4);
    return arena + size;
}
