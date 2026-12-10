/* Model instance transform matrices, point lighting structs, and Euler/VU0 builders. */
#ifndef ER_GFX_MODEL_MATRIX_H
#define ER_GFX_MODEL_MATRIX_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

#define MODEL_PI 3.1415927f
#define MODEL_TWO_PI 6.2831855f
#define WRAP_ANGLE(angle)                                                                    \
    (((angle) + MODEL_PI) - (f32)(s32)(((angle) + MODEL_PI) / MODEL_TWO_PI) * MODEL_TWO_PI - \
            MODEL_PI)

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 (pos[3] = light radius) */
    sceVu0FVECTOR color; /* 0x10 */
} ModelPointLight;

typedef struct {
    u64 tbp0 : 14;
    u64 tbw : 6;
    u64 psm : 6;
    u64 tw : 4;
    u64 th : 4;
    u64 tcc : 1;
    u64 tfx : 2;
    u64 cbp : 14;
    u64 cpsm : 4;
    u64 csm : 1;
    u64 csa : 5;
    u64 cld : 3;
} GsTex0Bits;

typedef struct {
    u16 tri_count; /* 0x00 */
    u16 pad02[3]; /* 0x02 */
    GsTex0Bits tex0; /* 0x08 */
    u8 pad10[0x10]; /* 0x10 */
} ModelStripHeader; /* 0x20 */

typedef struct {
    Uint128 pos; /* 0x00 */
    Uint128 rot; /* 0x10 */
    Uint128 scale; /* 0x20 */
    u16 strip_count; /* 0x30 */
    u16 pad32; /* 0x32 */
    ModelStripHeader *strips; /* 0x34 */
    u16 vert_count; /* 0x38 */
    u16 pad3A; /* 0x3A */
    void *verts; /* 0x3C */
    u16 norm_count; /* 0x40 */
    u16 pad42; /* 0x42 */
    void *norms; /* 0x44 */
    u32 pad48[2]; /* 0x48 */
} ModelPartDef; /* 0x50 */

typedef struct {
    u32 offset; /* 0x00 */
    u32 pad04[3]; /* 0x04 */
} ModelOmdSlot; /* 0x10 */

typedef struct {
    u32 pad00; /* 0x00 */
    u16 part_index; /* 0x04 */
    u16 pad06; /* 0x06 */
    u8 pad08[0x38]; /* 0x08 */
} ModelAnimEntry; /* 0x40 */

typedef struct {
    u8 pad00[0x80]; /* 0x000 */
    ModelAnimEntry *tracks[32]; /* 0x080 */
    u8 pad100; /* 0x100 */
    u8 active_slot; /* 0x101 */
    u8 pad102[2]; /* 0x102 */
} ModelAnimState;

typedef struct {
    u32 group_count; /* 0x00 */
    u8 *groups_ptr; /* 0x04 */
    u8 *tail_ptr; /* 0x08 */
    u32 tail_count; /* 0x0C */
    u32 pad10[4]; /* 0x10 */
} ModelHmdHeader; /* 0x20 */

void ModelXform_BuildPartMatrix(void *unused, Bone *part, sceVu0FMATRIX out_mat);
void ModelXform_BuildInstanceMatrix(ModelInstance *inst);
void ModelXform_BuildPlanarMatrix(ModelInstance *inst);
void ModelXform_BuildShadowViewMatrix(ModelInstance *inst);
void ModelXform_BuildXyzViewMatrix(
        ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
void ModelXform_BuildZyxViewMatrix(
        ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
void ModelXform_BuildWorldMatrixScaled(
        ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
void ModelXform_BuildBillboardViewMatrix(
        ModelInstance *inst, sceVu0FVECTOR pos, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
void ModelXform_BuildSkyBillboardMatrix(
        ModelInstance *inst, sceVu0FVECTOR rot, sceVu0FVECTOR scale);
void Matrix_BuildEulerZyx(sceVu0FMATRIX out_mat, sceVu0FVECTOR rot);
void Matrix_Multiply3x3(sceVu0FMATRIX dst, sceVu0FMATRIX lhs, sceVu0FMATRIX rhs);

extern sceVu0FMATRIX identity_matrix;
extern sceVu0FMATRIX D_001F57C0;
extern sceVu0FMATRIX D_001FF100;
extern sceVu0FMATRIX D_001FF140;
extern sceVu0FMATRIX world_view_matrix;
extern f32 game_camera_rot[];
#endif
