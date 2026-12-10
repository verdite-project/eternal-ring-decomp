/* Preload texture chunk table upload helper. */
#include "common.h"
#include "core/tex_preload.h"
#include "game/core.h"

extern char *Texture_UploadTableMode1(s32 guard_flag, char *base, s32 upload);

void Texture_PreloadArea(void) {
    volatile u8 reserved[0x80];
    u32 base;
    char *end;

    (void)reserved;
    base = (u32)memory_main_pool_addr;
    tex_preload_cursor = (char *)base;
    tex_preload_limit = (char *)base;
    end = Texture_UploadTableMode1(0, (char *)(base + 0x100000), 0);
    tex_preload_cursor = end;
    tex_preload_limit = (char *)(memory_main_pool_addr + 0x108880);
}
