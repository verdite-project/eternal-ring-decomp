/*
 * func_001198E8 (0x1198E8): near 141 of 194.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/collision.h"
#include "game/gfx.h"
#include "sdk/libgraph.h"

typedef struct {
    ModelInstance *model;
    u8 pad_04[0x50];
    f32 top;
} RecvEntry;
typedef struct {
    f32 unk_00;
    f32 range;
    f32 offset;
    u8 pad_0C[0x14];
} StageShadowDef;
typedef struct {
    u8 pad[0x10];
    f32 radius;
} HmdHead;
extern StageShadowDef D_001F5910[];
extern ModelInstance *D_00202F60[];
extern RecvEntry *D_00203F60[];
extern s32 D_0035B8C4;
extern s32 D_0035B8C8;
extern f32 D_0035B954;
extern f32 D_00358CD0;
void func_0010B188();

void func_001198E8(void) {
    sceVu0FVECTOR unused[2];
    u8 hidden[0x100];
    f32 alpha[0x100];
    StageShadowDef *def;
    ModelInstance *caster;
    ModelInstance *recv;
    RecvEntry *entry;
    f32 range;
    f32 inv_range;
    f32 offset;
    f32 min_alpha;
    f32 y;
    f32 radius;
    f32 strength;
    s32 i;
    s32 j;
    s32 skipped;

    if (D_0035B8C4 != 0 && D_0035B8C8 != 0) {
        def = &D_001F5910[current_stage_id];
        range = def->range;
        inv_range = 1.0f / range;
        offset = def->offset;
        min_alpha = D_0035B954;
        for (i = 0; i < D_0035B8C4; i++) {
            caster = D_00202F60[i];
            skipped = 0;
            y = caster->pos[1] + offset;
            radius = ((HmdHead *)caster->hmd_data)->radius;
            for (j = D_0035B8C8 - 1; j != -1; j--) {
                entry = D_00203F60[j];
                recv = entry->model;
                if (recv->flags & 0x80) {
                    skipped++;
                    hidden[j] = 1;
                } else if (hidden[j] = y < recv->pos[1]) {
                    skipped++;
                } else if (hidden[j] = y + range < recv->pos[1]) {
                    skipped++;
                } else if (entry->top < game_camera.pos[1]) {
                    skipped++;
                    hidden[j] = 1;
                } else {
                    strength = *(f32 *)((u8 *)recv->data + 0x1E8);
                    if (strength < D_00358CD0) {
                        skipped++;
                        hidden[j] = 1;
                    } else if (hidden[j] = CALL_UNPROTOTYPED(s32, Model_IsBeyondRangeXZ, ())(caster, recv->pos, strength * 60.0f + radius)) {
                        skipped++;
                    } else {
                        alpha[j] = strength * (range - (entry->top - recv->pos[1])) * inv_range;
                        if (alpha[j] < min_alpha) {
                            skipped++;
                            hidden[j] = 1;
                        }
                    }
                }
            }
            if (skipped != D_0035B8C8) {
                for (j = D_0035B8C8 - 1; j != -1; j--) {
                    if (hidden[j] == 0) {
                        func_0010B188(caster->linked_model, D_00203F60[j]->model, alpha[j]);
                    }
                }
            }
        }
        sceGsSyncPath(0, 0);
    }
}
