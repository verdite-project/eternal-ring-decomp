#ifndef ER_GAME_GFX_H
#define ER_GAME_GFX_H

#include "common.h"
#include "sdk/libmpeg.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "gs_reg.h"
#include "ee_cache.h"
#include "game/math.h"

/* The uncached alias of a pointer into EE main memory. */
#define EE_UNCACHED_PTR(p) ((u8 *)(((u32)(p) & 0x0FFFFFFF) | 0x20000000))

/* The screen top-left corner in GS primitive coordinates (2048 - 320, 2048 - 112). */
#define GS_SCREEN_ORIGIN_X 0x6C0
#define GS_SCREEN_ORIGIN_Y 0x790

/* The camera matrix every model draw multiplies its world matrix by. */
extern sceVu0FMATRIX world_view_matrix;
/* The matrix the camera matrix D_001FF180 is multiplied by to give world_view_matrix. */
extern sceVu0FMATRIX D_001FF100;
/* The world to camera matrix: rotation by the camera angles, then the eye translation
   (PlayerRenderWork.camera_matrix is the inverse of its rotation). */
extern sceVu0FMATRIX D_001FF180;
/* The view-screen matrix of a narrow field of view, the second one the display setup builds. */
extern sceVu0FMATRIX D_001FF140;
/* A matrix the display setup sets to identity. */
extern sceVu0FMATRIX D_001FF1C0;

/* The colour matrix the light code multiplies vertex colours by (rows 0-2 scale R, G, B):
   a VU0 matrix to the light code, three ColorRow records to Light_SetBrightnessMode. */
typedef union {
    sceVu0FMATRIX m;
    ColorRow row[4];
} ColorMatrix;

/* The light matrix LightMatrix_BuildScaled scales per model (the light matrix debug page edits
   it); the stage load copies its rows from the stage file as ColorRow records. */
extern ColorMatrix D_001F5880;
/* -0.0f, the sign test of LightMatrix_Build; in the .sdata of a unit not identified yet and
   read through lui, so declared without a size. */
extern f32 D_0035B948[];
extern ColorMatrix entity_color_matrix;
/* The matrix the model cull tests multiply a model's world matrix by. */
extern sceVu0FMATRIX D_001FF240;
/* The model cull distances: per axis, and squared for the full distance. */
extern f32 D_0035B838;
extern f32 D_0035B83C;

/* The product the model cull tests build on the scratchpad, and its translation x and z. */
#define SPR_CULL_MATRIX ((void *)SPR_VERTEX_BASE)
#define SPR_CULL_MATRIX_X (*(f32 *)0x70000030)
#define SPR_CULL_MATRIX_Z (*(f32 *)0x70000038)
/* The stage file's base light matrix and light colour matrix, kept for the time-of-day blend
   (it adds the sun direction to the first and tints the second with the sky colour). */
extern sceVu0FMATRIX D_001FF280;
extern sceVu0FMATRIX D_001FF2C0;
/* The stage file's fog near distance ([0]), scaled by the time-of-day blend. Declared without
   a size: retail addresses it absolutely, not as small data. */
extern f32 D_001FF318[];
/* The sky colour of each hour (0-23) that the time-of-day blend interpolates. */
extern sceVu0FVECTOR D_0032EAF0[24];

/* The RGBAQ data word of each GS double buffer's clear packets: [0] is clear0.rgbaq and
   [DBUFF_CLEAR1_RGBAQ] is clear1.rgbaq (sceGsDBuff in sdk/libgraph.h). */
#define DBUFF_CLEAR1_RGBAQ 0x1E

/* The GS RGBAQ word of a clear colour given as r, g, b floats (alpha 0x80, q 1). */
#define GS_CLEAR_RGBAQ(c) \
    ((u64)(c)[0] | (u64)(c)[1] << 8 | (u64)(c)[2] << 16 | 0x80000000 | 0x100000000)

extern u64 game_dbuff_clear_rgbaq[];
extern u64 game_dbuff_context2_clear_rgbaq[];
extern ModelInstance *stage_shadow_receivers[];
extern ActorCtrl *actor_shadow_casters[];
extern s32 stage_shadow_receiver_count;
extern s32 actor_shadow_caster_count;
/* The forward vector (0, 0, 1) that the look-at and item pickup code turn by the camera angles. */
extern const Vec4 D_00354380;
/* A unit scale vector and a colour of 128 per channel that particle spawners copy. */
extern const Vec4 D_00354390;
extern const Vec4 D_003543A0;

void Light_SetBrightnessMode(s32 mode);

/* The GS TEX0 register as bit fields. */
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

typedef union {
    u64 word;
    GsTex0Bits bits;
} GsTex0;

/* One strip of a model part as the OMD file stores it. */
typedef struct {
    u16 tri_count;
    u16 pad_02[2];
    u16 prim;
    GsTex0 tex0;
    u8 pad_10[8];
    u64 tex1;
} ModelStripHeader;

/* The S and T texture coordinates copied into a GIF strip vertex as one word. */
typedef union {
    u64 word;
    f32 uv[2];
} GsST;

/* Each model strip header is followed by its vertices. */
typedef struct {
    u16 vert_index;
    u16 norm_index;
    u16 pad_04[2];
    GsST st;
    f32 color[3];
    u8 pad_1C[4];
} ModelStripVertex;

typedef union {
    ModelStripHeader *head;
    ModelStripVertex *vert;
    const GsST *st;
} ModelStripCursor;

/* One part of a model as the OMD file stores it (ModelInstance.part_defs): its rest pose, its
   strips, and its vertices and normals as quadwords. */
typedef struct ModelPartDef {
    Uint128 pos;
    Uint128 rot;
    Uint128 scale;
    u16 strip_count;
    u16 pad_32;
    ModelStripHeader *strips;
    u16 vert_count;
    u16 pad_3A;
    sceVu0FVECTOR *verts;
    u16 norm_count;
    u16 pad_42;
    Uint128 *norms;
    u32 pad_48[2];
} ModelPartDef;

/* The head of a model's OMD data: its mesh slots, then its part definitions, follow. */
typedef struct {
    u16 part_count;
    u16 pad_02;
    u32 total_size;
    u32 unk_08;
    u8 pad_0C[4];
} ModelOmdHeader;

/* The part list head of a model's TP2 or OP2 data, 8 bytes into it: its part definitions follow. */
typedef struct {
    u16 part_count;
    u8 pad_02[6];
} ModelPartsHeader;

typedef struct {
    u32 point_count;
    u8 pad_04[0xC];
} ModelVmdHeader;

/* A position in a model's OMD, TP2 or OP2 data, read as whatever record starts there. */
typedef union {
    u8 *byte;
    ModelOmdHeader *header;
    ModelPartsHeader *parts;
    ModelOmdSlot *slot;
    ModelPartDef *part;
    ModelStripHeader *strip;
    ModelOp2Link *link;
    sceVu0FVECTOR *vec;
    Uint128 *quad;
} ModelOmdCursor;

/* One TM2 texture chunk: its header, then the image and the CLUT. */
typedef struct {
    s32 data_offset;
    s32 image_size;
    u8 pad_08[4];
    s32 second_clut_offset;
    GsTex0Bits tex0;
    u64 tex1;
    u8 image[0];
} TextureHeader;

/* A table of texture chunks (a model pack's or a stage's), entry offsets from the table start. */
typedef struct {
    s32 offset;
    s32 spare_word_a;
    s32 spare_word_b;
    s32 disabled;
} TextureTableEntry;

typedef struct {
    s32 packet_size;
    u32 entry_count;
    s32 spare_word_a;
    s32 spare_word_b;
    TextureTableEntry entries[0];
} TextureTableHeader;

/* A texture chunk address, summed as an integer: the table start plus the entry offset. */
typedef union {
    u32 addr;
    u8 *ptr;
} TextureChunkAddr;

/* An animation track's keyframe address, summed as an integer when a clip is bound: the pack
   stores an offset from the clip start. */
typedef union {
    u32 offset;
    AnimKeyframe *ptr;
} AnimKeyframeAddr;

/* A position in an animation clip as it is bound: the clip header, then its tracks, then their
   keyframes. */
typedef union {
    u8 *byte;
    AnimClip *clip;
    AnimTrack *track;
} AnimClipCursor;

/* The second half of a GS area save buffer: the pages at 0x2240 go to buffer + this. */
#define VRAM_SAVE_HALF 0x40000

/* A model's draw packet. Each mesh starts with three quadwords; each of its strips with a
   ModelStripHead whose DMA tag gives the vertex count (its quadword count less five, over four),
   then the ModelVertex records and one closing quadword. */
typedef struct {
    s32 dma_tag;
    u8 pad_04[0x7C];
} ModelStripHead;

typedef struct {
    f32 pos[4];
    f32 unk_10[4];
    f32 unk_20[4];
    f32 color[4];
} ModelVertex;

/* A model's HMD data (ModelInstance.hmd_data): group_count ModelHmdGroup records, each followed
   by its entries. An entry's target is a scratchpad quadword index until the loader relocates it. */
typedef struct {
    f32 *target;
    s32 color[3];
} ModelHmdEntry;

typedef struct {
    u16 entry_count;
    u8 pad_02[0x1E];
    ModelHmdEntry entries[0];
} ModelHmdGroup;

typedef union {
    u8 *bytes;
    struct ModelHmdHeader *header;
    ModelHmdGroup *group;
    ModelHmdEntry *entry;
    sceVu0FVECTOR *vert;
} ModelHmdCursor;

typedef struct ModelHmdHeader {
    u32 group_count;
    ModelHmdGroup *groups;
    sceVu0FVECTOR *verts;
    u32 vert_count;
    f32 radius;
    u8 pad_14[0xC];
} ModelHmdHeader;

/* A position in a model's draw packet, read as whatever record starts there. */
typedef union {
    u8 *byte;
    ModelStripHead *head;
    ModelVertex *vert;
} ModelPacketCursor;

/* The word of a model's draw packet that gives a mesh the matrix of its bone: the mesh's offset
   summed as an integer with the start of the packet's matrix words. */
typedef union {
    u32 addr;
    f32 (**matrix)[4];
} ModelPacketMatrixSlot;

/* A model pack: the models to bind into entity_model_slots, then their texture table. */
typedef struct {
    s32 count;
    s32 tex_offset;
    u8 pad_08[8];
} ModelPackHeader;

/* An animation pack: clip_count clips, each bound by ModelAnim_BindClip, follow this header and a
   0x10-byte record per clip. */
typedef struct {
    u32 clip_count;
    u8 pad_04[0xC];
} AnimPackHeader;

typedef struct {
    u8 slot;
    u8 pad_01;
    u8 kind;
    u8 pad_03[0xD];
} ModelPackEntry;

/* One 16-byte word of a GIF packet (a GIF tag or one vertex register's data). In the scratchpad
   it is only 4-byte aligned, so a copy moves it with unaligned double-word loads and stores. */
typedef struct {
    u32 words[4];
} GifQword;

/* One vertex of a textured immediate-mode primitive in a GIF packet: the ST, RGBAQ and XYZ2
   register data. */
typedef struct {
    f32 st[3];
    f32 st_pad;
    u32 rgbaq[4];
    u32 xyz[4];
} GifTexVertex;

/* One corner of a screen sprite: GS primitive coordinates (12.4 fixed point) and depth. */
typedef struct {
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s32 pad;
} SpriteVertex;

typedef union {
    SpriteVertex *screen;
    GifQword *color;
} ModelWorkCursor;

/* One vertex of an untextured point in a GIF packet: the RGBAQ and XYZ2 register data. */
typedef struct {
    GifQword rgbaq;
    SpriteVertex xyz;
} GifPointVertex;

/* The STQ, RGBAQ and XYZ registers of one GIF strip vertex. */
typedef struct {
    GsST st;
    f32 q;
    u32 q_pad;
    u32 rgbaq[4];
    u32 xyz[4];
} GifStripVertex;

/* The write position in a GIF packet, as a pointer to what is written next and as a DMA address. */
typedef union {
    GifQword *qw;
    GsAdPair *pair;
    GifTexVertex *tex_vert;
    GifPointVertex *point_vert;
    GifStripVertex *strip_vert;
} GifCursor;

/* The immediate-mode draw area of the scratchpad: the GIF tag of the primitive being built, the
   tags of the two A+D blocks that set up its texture, and the write position in the GIF packet
   being filled (one for the untextured primitives, one for the textured ones). */
typedef struct {
    sceVu0FMATRIX matrix;
    sceVu0FMATRIX light;
    u8 pad_80[8];
    s32 vert_count;
    s32 norm_count;
    GifQword prim_tag;
    GifQword tex_tag;
    GifQword tex2_tag;
    u8 pad_C0[0x10];
    GifPointVertex *strip_cursor;
    ModelPartDef *current_part;
    ModelStripHeader *strip_head;
    ModelStripVertex *strip_vert;
    GifCursor cursor;
    GifCursor tex_cursor;
} SprGifArea;

void GifPrim_DrawTexturedSprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void GifPrim_DrawTexturedSpriteContext2(
        s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void GifPrim_DrawSolidSprite(s32 *color, SpriteVertex *verts, u32 prim);
void GifPrim_DrawTexturedQuad(
        s32 colors[][4], SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void GifPrim_DrawShadedTriangle(
        s32 colors[][4], SpriteVertex *verts, u64 tex0, f32 tex_uv[][4], u32 prim);
void func_00109090(s32 *color, SpriteVertex *verts, u32 prim);
void GifPrim_DrawNearestSprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);

#define SPR_VERTEX_BASE 0x70000000
#define SPR_VERTEX_AT(base, index) ((SpriteVertex *)((index) * sizeof(SpriteVertex) + (base)))
#define SPR_GIF_AREA ((SprGifArea *)SPR_VERTEX_BASE)
/* Fog projection reuses the scratchpad for the array of projected vertices. */
#define SPR_SCREEN_VERTS ((sceVu0IVECTOR *)SPR_VERTEX_BASE)
#define SPR_SHADOW_VERTS ((SpriteVertex *)SPR_VERTEX_BASE)

/* A write position in a VIF1 DMA chain: DMA tags and VIF codes as words, data rows inline. */
typedef union {
    u32 *word;
    ColorRow *row;
} Vu1PacketCursor;

/* The VIF1 DMA chain buffers the VU1 model packet senders build (fixed addresses past the
   executable). */
extern u32 D_01ADCA20[];
extern u32 D_01ADCBB0[];
/* The fog terms the VU1 model packets carry with them. */
extern ColorRow D_001FF330;
/* The two GIF packet buffers the immediate-mode draws fill in turn, and which one is filled now
   (it flips after each packet is sent). */
extern GifQword *gif_packet_bufs[2];
extern s32 gif_packet_index;
/* An EE work buffer: the backup of the scratch VRAM texture pages, and the projected positions of
   the menu particles while their packet is built. */
extern SpriteVertex gfx_work_buffer[];
extern GifQword model_lit_colors[];

void Backdrop_DrawSkyQuad(void);
void Backdrop_DrawHorizonBand(void);
void Backdrop_DrawDepthFogLayers(void);
void gfx_enable_stage_model_groups(void);
void gfx_enable_stage_model_range(void);
void gfx_trigger_scene_subflag_group(void);
void gfx_reset_all_model_colors(void);
void gfx_set_primary_subflag(void);
void gfx_alloc_stage_slot_14700(void);
void gfx_mark_special_prop_models(void);
void Stage_EnableFirstActorEnvironmentMap(void);
void gfx_spawn_stage_particles_c(void);
void gfx_stage_nop_a(void);
void gfx_stage_nop_b(void);
void gfx_update_ambient_lightning(void);
void gfx_rotate_stage_gears(void);
void gfx_stage_nop_c(void);
void gfx_update_pendulum_stage(void);
void gfx_scroll_stage_slot_14700(void);
void gfx_w28_c_draw_center_flash_quad(void);
void gfx_w32_g_copy_vram_1_to_0(void);
void gfx_w32_g_copy_vram_0_to_1(void);
void GsState_SetTexA(s32 ta0, s32 aem, s32 ta1);
void GsState_SetFogColor(s32 red, s32 green, s32 blue);
void GsState_SetZbuf(s32 zbp, s32 psm, s32 zmsk, s32 context);
void GsState_SetTex1(s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 l, s32 k, s32 context);
void GsState_SetTex2(s32 psm, s32 cbp, s32 cpsm, s32 csm, s32 csa, s32 cld, s32 context);
void Screen_DrawAfterimage(void);
void Screen_DrawLetterbox(s32 top, s32 bottom);
void GsState_SetStageDefaults(void);
void GsState_SetBlackFogDefaults(void);
u8 *Model_AllocPartNodes(u8 *arena_ptr, ModelInstance *model);
void Model_ResetTransform(ModelInstance *model);
u8 *Model_LoadOmdFile(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc);
u8 *Model_ParseOmd(u8 *data, ModelInstance *model, s32 skip_alloc);
u8 *Model_ParseOmdKeepPartDefs(u8 *data, ModelInstance *model, s32 skip_alloc);
void ModelXform_BuildInstanceMatrix(ModelInstance *inst);
void ModelXform_BuildPlanarMatrix(ModelInstance *inst);
void ModelShadow_ProjectOntoSurface(ModelInstance *surface, ModelInstance *caster, f32 scale);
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
void Bone_TransformChildren(Bone *bone);
void GifPrim_DrawWorldLine(f32 *pos0, f32 *pos1, s32 *color0, s32 *color1, s32 depth_bias);
u8 *Model_BindSubOmd(u8 *data, ModelInstance *model);
u8 *Model_LoadOmdHeaderOnlyFile(char *filename, u8 *buf, ModelInstance *model, s32 unused);
u8 *Model_BindOmdHeaderOnly(u8 *data, ModelInstance *model, s32 unused);
u8 *Model_LoadOp2File(char *filename, u8 *buf, ModelInstance *model);
u8 *Model_LoadTp2File(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc);
u8 *Model_LoadVmdFile(char *filename, u8 *buf, ModelInstance *model);
u8 *Model_ParseVmd(u8 *data, ModelInstance *model);
u8 *Model_LoadHmdFile(char *filename, u8 *buf, ModelInstance *model);
s32 Movie_SendToIop(s32 dest, void *src, s32 size);
void Movie_LoadModule(const char *path);
s32 Movie_OpenFileWithSize(char *path, s32 *size);
s32 GsPacket_AddTexturedSprite(s32 packet, s32 *screen_rect, s32 *texture_rect);
s32 GsPacket_AddColorSprite(s32 packet, s32 *rect, u32 color);
s32 GsPacket_AddDmaTag(s32 packet, u32 spr, u32 addr, u32 irq, u32 tag_id, u32 pce, u32 qwc);
s32 GsPacket_AddGifTag(
        s32 packet, s64 regs, s32 nreg, s32 flg, s32 prim, s32 pre, s32 eop, s32 nloop);
s32 GsPacket_AddReg(s32 packet, s32 reg, s64 value);
s32 GsPacket_AddTexflush(s32 packet);
s32 GsPacket_AddTex1(
        s64 packet, u32 lcm, u32 mxl, u32 mmag, u32 mmin, u32 mtba, u32 lod_l, u64 lod_k);
s32 GsPacket_AddTex0(s64 packet, u32 tbp0, u32 tbw, u32 psm, u32 tex_width_log2,
        u32 tex_height_log2, u32 tcc, u32 tfx, u32 cbp, u32 cpsm, u32 csm, u32 csa, u32 cld);
s32 GsPacket_AddPrim(s32 packet, u32 prim, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst,
        u32 ctxt, u32 fix);
s32 GsPacket_AddUv(s32 packet, u32 tex_u, u32 tex_v);
s32 GsPacket_AddRgbaq(s64 packet, u32 red, u32 green, u32 blue, u32 alpha, u64 q_value);
s32 GsPacket_AddXyz2(s32 packet, u32 pos_x, u32 pos_y, u32 depth);
s32 GsPacket_AddFrame(s64 packet, u32 fbp, u32 fbw, u32 psm, u64 fbmsk);
s32 GsPacket_AddTest(
        s32 packet, u32 ate, u32 atst, u32 aref, u32 afail, u32 date, u32 datm, u32 zte, u32 ztst);
s32 GsPacket_AddScissor(s64 packet, u32 scax0, u32 scax1, u32 scay0, u64 scay1);
s32 GsPacket_AddXyOffset(s32 packet, u32 offset_x, u32 offset_y);
s32 GsPacket_AddPrmodecont(s32 packet, u32 use_prim);
s32 GsPacket_AddPrmode(
        s32 packet, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix);
s32 GsPacket_AddClamp(s64 packet, u64 wms, u64 wmt, u64 minu, u64 maxu, u64 minv, u64 maxv);
s32 GsPacket_AddBitbltbuf(s32 packet, u32 dest_base, u32 dest_width, u32 dest_format);
s32 GsPacket_AddTrxpos(s32 packet, u32 direction, u32 dest_x, u32 dest_y);
s32 GsPacket_AddTrxreg(s32 packet, u32 width, u32 height);
s32 GsPacket_AddTrxdir(s32 packet, u32 direction);
void Movie_PumpAudio(void);
void Movie_SetD3Chcr(s32 chcr);
void Movie_SetD4Chcr(s32 chcr);
void Movie_SendGifChain(u32 chain);
s32 Movie_VblankHandler(s32 cause);
s32 Movie_GifDmaHandler(s32 channel);
void Movie_StartDisplay(s32 field);
void Movie_StopDisplay(void);
void MovieVideo_Main(void *decoder_argument);
s32 Movie_OnMpegError(sceMpeg *mpeg, void *callback_data, void *user_data);
s32 Movie_OnMpegNoData(sceMpeg *mpeg, void *callback_data, void *user_data);
s32 Movie_OnMpegStopDma(sceMpeg *mpeg, void *callback_data, void *user_data);
s32 Movie_OnMpegRestartDma(sceMpeg *mpeg, void *callback_data, void *user_data);
s32 Movie_OnMpegBackground(sceMpeg *mpeg, void *callback_data, void *user_data);
void Sprite_DrawFullscreenQuad(s32 red, s32 green, s32 blue, s32 alpha);
void Sprite_DrawFullscreenOverlayBoth(s32 red, s32 green, s32 blue, s32 alpha);
void tex_ops_a_load_vram_pair(s32 use_alt);
void tex_ops_a_store_vram_pair(s32 use_alt);
void tex_ops_a_load_vram_half(s32 slot);
void tex_ops_a_load_slot_buffers(s32 slot);
void ModelAnim_BlendHermite(
        f32 *dst, f32 *start, f32 *end, f32 *out_tangent, f32 *in_tangent, f32 blend_t);
void ModelAnim_SelectClip(ModelInstance *model, s32 slot);
void Model_GetPartFacingAngles(ModelInstance *model, s32 part_id, f32 *out_angles);
void tex_ops_c_nop(void);
void tex_ops_c_run_active_callbacks(void);
u8 *Texture_UploadChunkGuarded(const char *filename, u8 *chunk, s32 upload);
u8 *Texture_UploadChunk(u8 *chunk, s32 upload);
void Texture_UploadTableAll(u8 *base);
void Texture_SendTexFlush(void);
void Texture_UploadUiPage(s32 image, s32 tex_vram, s32 clut_vram);
void Texture_UploadStagePage(s32 unused, s32 page);
u8 *Texture_UploadTableGuarded(const char *filename, u8 *base, s32 upload);
u8 *Texture_UploadTableMode1(s32 guard_flag, u8 *base, s32 upload);
u8 *Texture_UploadTable(u8 *base, s32 upload);
void Texture_LoadTm2(TextureHeader *header);

/* The texture table of the loaded model pack. */
extern u8 *tex_table_base_ptr;
/* Which half of the double-buffered frame the GS draws into this frame (context 1 or 2). */
extern s32 context1_buffer_half;
/* The same for the context 2 double buffer. */
extern s32 context2_buffer_half;
/* The A+D packet buffers of the GS state setters (GsAdCursor in gs_reg.h walks them). */
extern Bone static_clip_bones[];
extern s32 tex_slot_upper_bank;
extern u32 gs_stage_state_packet[];
extern u32 gs_black_fog_state_packet[];
extern u32 gs_alpha_packet[];
extern u32 gs_test_packet[];
extern u32 gs_zbuf_packet[];
extern u32 gs_texa_packet[];
extern u32 gs_fogcol_packet[];
extern u32 gs_tex1_packet[];
extern u32 gs_tex2_packet[];
extern u32 gs_reverse_copy_packet[];
extern u32 gs_copy_packet[];

void Vram_SaveTexturePages(void);
void Vram_RestoreTexturePages(void);
void Vu1_UploadMicroprograms(void);
u8 *ModelAnim_BindClip(u8 *data, ModelInstance *model, s32 relocate);
u8 *ModelAnim_LoadMi2File(const char *filename, u8 *data, ModelInstance *model, s32 relocate);
u8 *ModelAnim_LoadMixFile(const char *filename, u8 *data, ModelInstance *model, s32 relocate);
u8 *ModelAnim_BindPack(u8 *data, ModelInstance *model, s32 relocate);
u8 *ModelAnim_BindStaticClip(u8 *data, ModelInstance *model);
void Model_FindFirstMarkerPosition(ModelInstance *model, s32 part_id, f32 *out_pos);
void Model_FindMarkerPosition(ModelInstance *model, s32 part_id, f32 *out_pos, s32 skip);
s32 Model_CountMarkerStrips(ModelInstance *model, s32 part_id);
void ModelShadow_Draw(ModelInstance *model);
void Texture_CaptureTableToSlot(void *buf, s32 slot_idx);
void Vram_BackupFrame(void);
s32 ModelCull_AllVmdPointsOutside(ModelInstance *model);
s32 ModelCull_Test(ModelInstance *model);
s32 ModelCull_TestWide(ModelInstance *model);
s32 ModelCull_TestSmall(ModelInstance *model);
void Vram_RestoreFrame(void);
void ModelPacket_BindBoneMatrices(ModelInstance *model);
void ModelPacket_SendToVu1WithVectors(void *packet, sceVu0FMATRIX view_mat, sceVu0FMATRIX light_mat,
        sceVu0FMATRIX color_mat, f32 *vec0, f32 *vec1, ModelInstance *model);
void ModelPacket_SendToVu1(
        void *packet, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, ModelInstance *model);
void ModelPacket_BindLinkedBoneMatrices(ModelInstance *model);
void ModelPacket_BindSubBoneMatrices(ModelInstance *model);
void ModelPacket_BindAltBoneMatrices(ModelInstance *model);
void GsState_SetAlpha(s32 a, s32 b, s32 c, s32 d, s32 fix, s32 context);
void GsState_SetTest(s32 alpha_test, s32 alpha_method, s32 alpha_ref, s32 alpha_fail,
        s32 dest_alpha_test, s32 dest_alpha_mode, s32 depth_test, s32 depth_method, s32 context);
u8 *Model_ParseTp2(u8 *data, ModelInstance *model, s32 skip_alloc);
u8 *Model_ParseOp2(u8 *data, ModelInstance *model);
u8 *Model_ParseTp2ToArena(u8 *data, ModelInstance *model, u8 **arena);
u8 *ModelAnim_BindClipToNewBank(u8 *data, ModelInstance *model, u8 **arena);
u8 *Model_ParseHmd(u8 *data, ModelInstance *model);
s32 MovieAudio_SendTwoAreas(s32 first_dest, s32 first_dest_size, s32 second_dest,
        s32 second_dest_size, u8 *first_src, s32 first_src_size, u8 *second_src,
        s32 second_src_size);
s32 Model_FindPartBone(ModelInstance *model, s32 part);
void ModelAnim_StepActiveClip(ModelInstance *model);
s32 ModelAnim_IsClipFinished(ModelInstance *model);
s32 ModelAnim_BlendToClip(ModelInstance *model, u8 slot, f32 amount);
s32 ModelAnim_BlendToClipWithRotationLimits(
        ModelInstance *model, u8 slot, f32 amount, f32 step_min, f32 step_max);
void LightMatrix_BuildScaled(
        ModelInstance *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);

/* Cleared before the particle passes; the model draws read it. */
extern u64 model_strip_tex0;
extern const Vec4 model_strip_default_color;

/* Model draw calls pass a mode and, for the textured variant, TEX0.
   Both routines overwrite those extra arguments before reading them. */
void Model_DrawLitTexturedStrips(ModelInstance *model, s32 unused_mode);
void Model_DrawEnvironmentMappedStrips(ModelInstance *model, s32 unused_mode, u64 unused_tex0);
void ModelShadow_DrawSilhouette(ModelInstance *model);
void Model_DrawSkyStrips(ModelInstance *model, s32 billboard);
s32 tex_ops_b_check_depth_cull(ModelInstance *inst);
void Model_DrawLitStrips(ModelInstance *model, s32 build_instance);
void Model_DrawProjectedStrips(ModelInstance *model, s32 unused_mode);
void Model_DrawOpaqueFoggedStrips(ModelInstance *model, f32 *color);
void Model_DrawFoggedStrips(ModelInstance *model, f32 *color);
void Model_DrawTexturedStrips(ModelInstance *model, f32 *color);
void Model_DrawOpaqueTexturedStrips(ModelInstance *model, f32 *color);
void LightMatrix_Build(ModelInstance *model, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
void ModelXform_BuildPartMatrix(void *unused, Bone *part, sceVu0FMATRIX out_mat);
u8 *Model_CopyDrawPacket(u8 *arena, ModelInstance *model);
u8 *ModelAnim_CopyPartVerts(u8 *arena, ModelInstance *model);
void func_00113AC8(ModelInstance *model, s32 part);
void Model_SyncTextureBank(ModelInstance *model);
void Model_ApplyPointLight(ModelInstance *model, u8 *packet, f32 *light, Vec4 *color);
void func_001152D8(ModelInstance *model, u8 *packet, s32 period, f32 amplitude);
void func_00115408(ModelInstance *model, u8 *packet, f32 amplitude, s32 period);
void core_w29_a_set_packet_prim_bits(ModelInstance *model, u8 *packet_data, s32 prim_bits);
void ModelPacket_SetColor(ModelInstance *model, u8 *packet, Vec4 *color);
void ModelPacket_SetMeshColor(ModelInstance *model, u8 *packet, s32 mesh, Vec4 *color);
void ModelPacket_MirrorAxes(ModelInstance *model, u8 *packet, Vec4 *axis);
void func_00115AC8(ModelInstance *model, u8 *packet);
void func_00115B78(ModelInstance *model);
void func_00115C08(ModelInstance *model);
void func_00115C78(ModelInstance *model);
void GsVram_CopyRectReverse(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
        s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y);
void GsVram_ShiftDown(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);
void GsVram_ShiftLeft(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_x);
void GsVram_CopyRect(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
        s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y);
void GsVram_ShiftUp(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);

static inline s32 GsState_FogChannelInline(f32 shade) {
    /* A one-element array keeps the three colour arguments on a single conversion. */
    f32 channel[1];

    channel[0] = shade;

    return channel[0];
}

/* Use once per function. The back edge to the VU transfer keeps the exit unpadded.
   Keep the transfer in one statement to issue the clip read right after ST. */
#define MODEL_WRITE_FOG_STRIP(src, dst, count, base, screen, q_value, history) \
    do {                                                                       \
        ModelStripVertex *vertex;                                              \
        const GsST *texture;                                                   \
        GsST st;                                                               \
        s32 clip_flags;                                                        \
        do {                                                                   \
next_fog_vertex:                                                               \
            vertex = (src).vert;                                               \
            EE_PREFETCH(0, vertex + 1);                                        \
            texture = &vertex->st;                                             \
            (screen) = SPR_VERTEX_AT(base, vertex->vert_index);                \
            VU0_LOAD_STRIP_POS(screen);                                        \
            (src).st = texture;                                                \
            st = *(src).st;                                                    \
            (src).vert = vertex;                                               \
            VU0_STORE_STRIP_VERTEX((dst).strip_vert);                          \
        } while (0);                                                           \
        (dst).strip_vert->st = st;                                             \
        clip_flags = (screen)->pad;                                            \
        (history) = (((history) << 1) & 7) | ((clip_flags & 0x8000) >> 15);    \
        if ((history) != 0) {                                                  \
            clip_flags = (dst).strip_vert->xyz[3];                             \
            (dst).strip_vert->xyz[3] = clip_flags | 0x8000;                    \
        }                                                                      \
        (dst).strip_vert->q = (q_value);                                       \
        (src).vert++;                                                          \
        (dst).strip_vert++;                                                    \
        if (--(count) != 0) {                                                  \
            goto next_fog_vertex;                                              \
        }                                                                      \
    } while (0)

/* Waits until the path-2 DMA and the GIF are idle after an image transfer (needs sdk/eeregs.h). */
#define GS_WAIT_TRANSFER_IDLE()                                                     \
    do {                                                                            \
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) { \
        }                                                                           \
    } while (0)

#endif
