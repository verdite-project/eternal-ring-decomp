/* The stage scene: the frame draw, the stage colours and matrices, the model slot arrays and the
   texture table switch. */
#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"

INCLUDE_ASM(func_00117FC0);
INCLUDE_ASM(func_00118FF8);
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
