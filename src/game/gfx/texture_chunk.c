/* Single TM2 texture chunk traversal and guarded upload entry. */
#include "gfx/texture.h"
#include "core/guard_stubs.h"
#include "game/gfx.h"
#include "game/ui.h"

static void Texture_UnusedStub(void);

u8 *Texture_UploadChunkGuarded(int guard_flag, u8 *chunk, int upload) {
    u8 *next;

    System_GuardCheckStubA(guard_flag, chunk);
    next = Texture_UploadChunk(chunk, upload);

    return next;
}

u8 *Texture_UploadChunk(u8 *chunk, int upload) {
    TextureHeader *header = (TextureHeader *)chunk;

    if (upload) {
        Texture_LoadTm2(header);
    }

    return chunk + header->data_offset;
}

static void Texture_UnusedStub(void) {}
