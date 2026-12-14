/* The stage scene: the frame draw, the stage colours and matrices, the model slot arrays and the
   texture table switch. */
#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

INCLUDE_ASM(func_00117FC0);

/* Each store recomputes the clear RGBAQ word, as retail does. */
u8 *Stage_LoadLightAndFog(u8 *end) {
    StageControl *header;
    StageFog *fog;

    header = memory_arena->stage_header;
    fog = &header->fog;
    game_dbuff_clear_rgbaq[0] = GS_CLEAR_RGBAQ(fog->clear_color);
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = GS_CLEAR_RGBAQ(fog->clear_color);
    game_dbuff_context2_clear_rgbaq[0] = GS_CLEAR_RGBAQ(fog->clear_color);
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = GS_CLEAR_RGBAQ(fog->clear_color);
    entity_color_matrix.row[0] = fog->light_color[0];
    entity_color_matrix.row[1] = fog->light_color[1];
    entity_color_matrix.row[2] = fog->light_color[2];
    if (fog->has_ambient != 0) {
        entity_color_matrix.m[3][0] = fog->ambient[0];
        entity_color_matrix.m[3][1] = fog->ambient[1];
        entity_color_matrix.m[3][2] = fog->ambient[2];
    } else {
        entity_color_matrix.m[3][0] = 0.0f;
        entity_color_matrix.m[3][1] = 0.0f;
        entity_color_matrix.m[3][2] = 0.0f;
    }

    Vector_Copy(D_001FF280[0], D_001F5880.m[0]);
    Vector_Copy(D_001FF280[1], D_001F5880.m[1]);
    Vector_Copy(D_001FF280[2], D_001F5880.m[2]);
    Vector_Copy(D_001FF280[3], D_001F5880.m[3]);
    Vector_Copy(D_001FF2C0[0], entity_color_matrix.m[0]);
    Vector_Copy(D_001FF2C0[1], entity_color_matrix.m[1]);
    Vector_Copy(D_001FF2C0[2], entity_color_matrix.m[2]);
    Vector_Copy(D_001FF2C0[3], entity_color_matrix.m[3]);
    D_001F5880.row[0] = fog->light_matrix[0];
    D_001F5880.row[1] = fog->light_matrix[1];
    D_001F5880.row[2] = fog->light_matrix[2];
    Vector_Copy(stage_clear_color, fog->clear_color);
    Vector_Copy(stage_loaded_fog_vec, fog->fog_vec);
    Vector_CopyQuadword(stage_fog_color, &fog->red);
    game_work_state.alt_tex_table_active = 0;

    return end;
}

INCLUDE_ASM(func_00119318);

/* Retail called the VRAM store without a prototype in scope. */
void Stage_SelectTextureTable(s32 table) {
    if (table == 1) {
        Texture_UploadTableAll(memory_arena->tex_table);
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        game_work_state.alt_tex_table_active = 0;
    } else {
        Texture_UploadTableAll(memory_arena->alt_tex_table);
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        game_work_state.alt_tex_table_active = 1;
    }
}
