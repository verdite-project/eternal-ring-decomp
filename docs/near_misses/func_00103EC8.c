/*
 * func_00103EC8 (0x103EC8): near 23 off on an opcode-aligned diff (36 against 40
 * instructions). Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Builds against the tree headers.
 */
#include "common.h"
#include "actor.h"
#include "game/gfx.h"

u8 *func_00103EC8(u8 *data, ModelInstance *model) {
    ModelHmdHeader *hmd = (ModelHmdHeader *)data;
    ModelHmdCursor end;
    ModelHmdGroup *group;
    ModelHmdEntry *entry;
    u32 count;
    u32 i;
    u32 n;
    u32 j;

    count = hmd->group_count;
    end.group = (ModelHmdGroup *)data;
    model->hmd_data = end.group;
    end.group = (ModelHmdGroup *)((ModelHmdHeader *)end.group + 1);
    hmd->groups = end.group;
    group = end.group;
    for (i = 0; i < count; i++) {
        n = group->entry_count;
        entry = group->entries;
        end.group++;
        for (j = 0; j < n; j++) {
            entry->target = (entry->target << 4) + 0x70000100;
            entry++;
        }
        end.entry += n;
        group = (ModelHmdGroup *)entry;
    }
    hmd = model->hmd_data;
    hmd->tail = (u8 *)end.entry;
    return (u8 *)(end.entry + hmd->tail_count);
}
