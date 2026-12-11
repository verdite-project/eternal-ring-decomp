/*
 * func_0010AAA0 (0x10AAA0): near 30 of 442.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game_work.h"
#include "gs_reg.h"

typedef struct {
    u32 w[4];
} GifTagWords;

typedef struct {
    f32 v[4];
} __attribute__((aligned(8))) SkyColorF;

typedef struct {
    s32 v[4];
} __attribute__((aligned(8))) SkyColorI;

typedef struct {
    u16 index;
    u8 pad_02[6];
    u64 st;
    u8 pad_10[0x10];
} ModelStripRef;

typedef struct {
    u64 st;
    f32 q;
    u32 pad_0C;
    s32 rgba[4];
    s32 xyzf[4];
} SkyVertex;

typedef union {
    Uint128 *qw;
    GifTagWords *tag;
    GsAdPair *pair;
    SkyVertex *vert;
} SkyPacketCursor;

typedef union {
    ModelStripHeader *head;
    ModelStripRef *ref;
} ModelStripCursor;

typedef struct {
    s32 pad_00[3];
    s32 depth;
    u8 pad_10[0x10];
} StageSkyParams;

extern const SkyColorF D_00354140;
extern const SkyColorI D_00354170;
extern StageSkyParams D_001F5910[];
extern s32 D_0035B898;
extern Uint128 *D_0035B920[2];

#define SPR_SKY_SCREEN ((sceVu0IVECTOR *)0x70000000)

#define VU0_COPY_QWORDS2(dst0, src0, dst1, src1)                     \
    __asm__ volatile("lqc2 $vf16, 0(%2)\n"                              \
                     "lqc2 $vf17, 0(%3)\n"                              \
                     "vnop\n"                                        \
                     "vnop\n"                                        \
                     "sqc2 $vf16, %0\n"                              \
                     "sqc2 $vf17, %1\n"                              \
            : "=m"(*(Uint128 *)(dst0)), "=m"(*(Uint128 *)(dst1)) \
            : "r"(src0), "r"(src1))

void func_0010AAA0(ModelInstance *model, s32 billboard) {
    SkyColorF fcol;
    SkyColorI icol;
    sceVu0FVECTOR spare[2];
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    sceVu0FMATRIX light;
    sceVu0FMATRIX color;
    GifTagWords vert_tag;
    GifTagWords tex_tag;
    sceVu0FMATRIX mat;
    s32 sync;
    u32 fog_bit;
    s32 depth;
    ModelPartDef *mesh;
    sceVu0FVECTOR *vert;
    sceVu0IVECTOR *spr;
    ModelStripCursor strip;
    ModelStripCursor ref;
    SkyPacketCursor pkt;
    s32 i;
    s32 n;
    s32 k;
    u32 adc;
    u32 prim;
    s32 left;
    s32 next;

    fcol = D_00354140;
    icol = D_00354170;
    sync = 1;
    fog_bit = 0x100000;
    Texture_SendTexFlush();
    Vector_Scale(fcol.v, entity_color_matrix.m[3], 255.0f);
    Vector_ToInt(icol.v, fcol.v);
    if (stage_control->pad_DC[5] == 0) {
        fog_bit = 0;
    }
    depth = -(D_001F5910[current_stage_id].depth << 4);
    if (billboard) {
        ModelXform_BuildSkyBillboardMatrix(model, model->rot, model->scale);
    }
    for (i = 0; i < model->part_count; i++) {
        CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                model, &model->bones[i], model->bones[i].mat);
    }
    vert_tag.w[2] = 0x412;
    tex_tag.w[0] = 0x8005;
    tex_tag.w[1] = 0x10004000;
    tex_tag.w[2] = 0xE;
    tex_tag.w[3] = 0;
    vert_tag.w[3] = 0;
    fog_near[3] = stage_control->fog.fog_near;
    fog_far[3] = stage_control->fog.fog_far;
    LightMatrix_BuildScaled(model, light, color);
    Vu0_LoadFogTerms(fog_near, fog_far);
    for (i = 0; i < model->part_count; i++) {
        mesh = &model->part_defs[i];
        n = mesh->vert_count;
        vert = mesh->verts;
        Matrix_Multiply(mat, model->view_mat, model->bones[i].mat);
        mat[3][2] = 65536.0f;
        Vu0_LoadMatrix(mat);
        spr = SPR_SKY_SCREEN;
        k = n / 3;
        k--;
        while (k != -1) {
            Vu0_ProjectToScreen3(spr[0], spr[1], spr[2], vert[0], vert[1], vert[2]);
            spr[0][1] += depth;
            spr[1][1] += depth;
            spr[2][1] += depth;
            spr[0][3] = 8192.0f - (vert[0][0] * vert[0][0] + vert[0][1] * vert[0][1]) * 0.125f;
            spr[1][3] = 8192.0f - (vert[1][0] * vert[1][0] + vert[1][1] * vert[1][1]) * 0.125f;
            spr[2][3] = 8192.0f - (vert[2][0] * vert[2][0] + vert[2][1] * vert[2][1]) * 0.125f;
            if (spr[0][3] < 0) {
                spr[0][3] = 0;
            } else if (spr[0][3] > 0xFF0) {
                spr[0][3] = 0xFF0;
            }
            spr[0][3] = ((u32)spr[0][2] > 0xFFFFFF || ((spr[0][0] | spr[0][1]) & 0xFFFF0000)) ? spr[0][3] | 0x8000 : spr[0][3];
            if (spr[1][3] < 0) {
                spr[1][3] = 0;
            } else if (spr[1][3] > 0xFF0) {
                spr[1][3] = 0xFF0;
            }
            spr[1][3] = ((u32)spr[1][2] > 0xFFFFFF || ((spr[1][0] | spr[1][1]) & 0xFFFF0000)) ? spr[1][3] | 0x8000 : spr[1][3];
            if (spr[2][3] < 0) {
                spr[2][3] = 0;
            } else if (spr[2][3] > 0xFF0) {
                spr[2][3] = 0xFF0;
            }
            spr[2][3] = ((u32)spr[2][2] > 0xFFFFFF || ((spr[2][0] | spr[2][1]) & 0xFFFF0000)) ? spr[2][3] | 0x8000 : spr[2][3];
            vert += 3;
            spr += 3;
            k--;
        }
        k = n % 3;
        k--;
        while (k != -1) {
            Vu0_ProjectToScreen(spr[0], vert[0]);
            spr[0][3] = 8192.0f - (vert[0][0] * vert[0][0] + vert[0][1] * vert[0][1]) * 0.125f;
            if (spr[0][3] < 0) {
                spr[0][3] = 0;
            } else if (spr[0][3] > 0xFF0) {
                spr[0][3] = 0xFF0;
            }
            if ((u32)spr[0][2] > 0xFFFFFF || ((spr[0][0] | spr[0][1]) & 0xFFFF0000)) {
                spr[0][3] |= 0x8000;
            }
            spr++;
            k--;
            vert++;
        }

        left = mesh->strip_count;
        strip.head = mesh->strips;
        prim = fog_bit | 0x30004000;
        do {
            next = left - 1;
            pkt.qw = D_0035B920[D_0035B898];
            k = strip.head->tri_count;
            vert_tag.w[0] = k | 0x8000;
            *pkt.tag = tex_tag;
            pkt.tag++;
            pkt.pair[1].data = *(u64 *)&strip.head->tex0;
            pkt.pair[1].reg = GS_REG_TEX0_1;
            pkt.pair[0].data = *(u64 *)&strip.head->pad_10[8];
            pkt.pair[0].reg = GS_REG_TEX1_1;
            pkt.pair[2].data = 0;
            pkt.pair[2].reg = GS_REG_CLAMP_1;
            pkt.pair += 3;
            pkt.pair[0].data = 4;
            pkt.pair[0].reg = 0x1C;
            pkt.pair[1].data = *(u64 *)&strip.head->tex0;
            pkt.pair[1].reg = GS_REG_TEX2_1;
            pkt.pair += 2;
            vert_tag.w[1] = ((strip.head->pad_02[2] & 0x7FF) << 15) | prim;
            *pkt.tag = vert_tag;
            pkt.tag++;
            ref.ref = (ModelStripRef *)(strip.head + 1);
            adc = 0;
            do {
                spr = &SPR_SKY_SCREEN[ref.ref->index];
                VU0_COPY_QWORDS2(pkt.vert->xyzf, spr, pkt.vert->rgba, icol.v);
                adc = ((adc << 1) & 7) | ((spr[0][3] & 0x8000) >> 15);
                if (adc != 0) {
                    pkt.vert->xyzf[3] |= 0x8000;
                }
                pkt.vert->st = ref.ref->st;
                pkt.vert->q = 1.0f;
                pkt.vert->rgba[3] = 0x80;
                ref.ref++;
                pkt.vert++;
            } while (--k != 0);
            strip = ref;
            if (sync) {
                sync = 0;
                sceGsSyncPath(0, 0);
            }
            GifDma_SendSprChain((u32)D_0035B920[D_0035B898], pkt.qw - D_0035B920[D_0035B898]);
            D_0035B898 = D_0035B898 == 0;
            left = next;
        } while (left != 0);
    }
}
