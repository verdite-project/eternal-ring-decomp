#include "common.h"
#include "include_asm.h"
#include "game/ui.h"

void Ui_InitImageTable(UiImageBlock *block) {
    s32 i;

    for (i = 127; i >= 0; i--) {
        ui_image_headers[i] = &block->headers[i];
    }

    ui_image_data = block->data;
}

INCLUDE_ASM(func_00165420);
