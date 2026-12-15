/* Preload texture chunk table upload helper. */
#include "common.h"
#include "game/core.h"
#include "game/gfx.h"

void Texture_PreloadArea(void) {
    /* Retail reserves a work area during the texture upload. */
    volatile u8 reserved[0x80];
    u8 *base;
    u8 *end;

    (void)reserved;
    base = memory_main_pool_addr;
    tex_preload_cursor = base;
    tex_preload_limit = base;
    end = Texture_UploadTableMode1(0, base + 0x100000, 0);
    tex_preload_cursor = end;
    tex_preload_limit = memory_main_pool_addr + 0x108880;
}
