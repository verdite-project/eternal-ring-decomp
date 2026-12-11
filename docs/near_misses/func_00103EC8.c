/*
 * func_00103EC8 (0x103EC8): near 32 of 35.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00103EC8.headers.diff.
 */
u8 *func_00103EC8(void *data, ModelInstance *model) {
    ModelHmdHeader *hmd = data;
    ModelHmdCursor end;
    ModelHmdCursor p;
    u32 count;
    u32 i;
    u32 n;
    u32 j;

    end.byte = data;
    count = hmd->group_count;
    model->hmd_data = end.byte;
    end.byte += sizeof(ModelHmdHeader);
    hmd->groups = end.group;
    p.group = end.group;
    for (i = 0; i < count; i++) {
        n = p.group->entry_count;
        p.group++;
        end.group++;
        for (j = n; j != 0; j--) {
            p.entry->target = (p.entry->target << 4) + 0x70000100;
            p.entry++;
        }
        end.entry += n;
    }
    hmd = model->hmd_data;
    hmd->tail = end.byte;
    return end.byte + hmd->tail_count * sizeof(ModelHmdEntry);
}
