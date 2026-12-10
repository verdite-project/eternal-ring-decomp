/* Texture table upload helpers and GS TEXFLUSH GIF packet submission. */
#include "gfx/texture.h"
#include "gfx/gs.h"
#include "core/guard_stubs.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/ui.h"

#define TEXFLUSH_TAG_QWC 2

static u32 texflush_packet[0xC];

void Texture_SendTexFlush(void) {
    u32 *cursor;

    cursor = texflush_packet;
    *cursor++ = DMA_TAG_ID_END | TEXFLUSH_TAG_QWC;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x8001;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    *cursor++ = 0xFFFFFFFFU;
    *cursor++ = 0;
    *cursor++ = GS_REG_TEXFLUSH;
    *cursor = 0;
    FlushCache(0);
    while (*D2_CHCR & D_CHCR_STR) {
    }

    *D2_MADR = 0;
    *D2_TADR = (int)texflush_packet;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

u8 *Texture_UploadTableGuarded(int guard_flag, u8 *base, int upload) {
    u8 *cursor;
    TextureTableHeader *header;
    TextureTableEntry *entry;
    u32 i;

    cursor = base;
    header = (TextureTableHeader *)cursor;
    System_GuardCheckStubA(guard_flag, cursor);
    cursor += sizeof(TextureTableHeader);
    entry = (TextureTableEntry *)cursor;
    cursor += header->entry_count * sizeof(TextureTableEntry);
    for (i = 0; i < header->entry_count; i++) {
        cursor = Texture_UploadChunk((u8 *)(entry[i].offset + (int)base), upload);
    }

    return cursor;
}

u8 *Texture_UploadTableMode1(int guard_flag, u8 *base, int upload) {
    u8 *cursor;
    TextureTableHeader *header;
    TextureTableEntry *entry;
    u32 i;

    cursor = base;
    header = (TextureTableHeader *)cursor;
    CdArchive_ReadEntry(guard_flag, cursor, 0, 1);
    CdArchive_WaitAll();
    cursor += sizeof(TextureTableHeader);
    entry = (TextureTableEntry *)cursor;
    cursor += header->entry_count * sizeof(TextureTableEntry);
    for (i = 0; i < header->entry_count; i++) {
        cursor = Texture_UploadChunk((u8 *)(entry[i].offset + (int)base), upload);
    }

    return cursor;
}

u8 *Texture_UploadTable(u8 *base, int upload) {
    u8 *cursor;
    TextureTableHeader *header;
    TextureTableEntry *entry;
    u32 i;

    cursor = base;
    header = (TextureTableHeader *)cursor;
    cursor += sizeof(TextureTableHeader);
    entry = (TextureTableEntry *)cursor;
    cursor += header->entry_count * sizeof(TextureTableEntry);
    for (i = 0; i < header->entry_count; i++) {
        cursor = Texture_UploadChunk((u8 *)(entry[i].offset + (int)base), upload);
    }

    return cursor;
}

void Texture_UploadTableAll(u8 *base) {
    u8 *cursor;
    void *raw;
    TextureTableHeader *header;
    TextureTableEntry *entry;
    TextureChunkAddr chunk;
    u32 i;

    cursor = base;
    raw = cursor;
    header = raw;
    cursor += sizeof(TextureTableHeader);
    raw = cursor;
    entry = raw;
    cursor += header->entry_count * sizeof(TextureTableEntry);
    for (i = 0; i < header->entry_count; i++) {
        chunk.addr = entry[i].offset + (u32)base;
        cursor = Texture_UploadChunk(chunk.ptr, 1);
    }
}
