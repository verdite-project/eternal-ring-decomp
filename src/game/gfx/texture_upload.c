/* Texture table upload helpers and GS TEXFLUSH GIF packet submission. */
#include "gfx/texture.h"
#include "gfx/gs.h"
#include "core/guard_stubs.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "game/gfx.h"
#include "game/ui.h"

#define TEXFLUSH_TAG_QWC 2

extern void func_001C16C0(int guard_flag, char *base, int flags, int mode);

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

char *Texture_UploadTableGuarded(int guard_flag, char *base, int upload) {
    char *cursor;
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
        cursor = Texture_UploadChunk((char *)(entry[i].offset + (int)base), upload);
    }

    return cursor;
}

char *Texture_UploadTableMode1(int guard_flag, char *base, int upload) {
    char *cursor;
    TextureTableHeader *header;
    TextureTableEntry *entry;
    u32 i;

    cursor = base;
    header = (TextureTableHeader *)cursor;
    func_001C16C0(guard_flag, cursor, 0, 1);
    CdArchive_WaitAll();
    cursor += sizeof(TextureTableHeader);
    entry = (TextureTableEntry *)cursor;
    cursor += header->entry_count * sizeof(TextureTableEntry);
    for (i = 0; i < header->entry_count; i++) {
        cursor = Texture_UploadChunk((char *)(entry[i].offset + (int)base), upload);
    }

    return cursor;
}

char *Texture_UploadTable(char *base, int upload) {
    char *cursor;
    TextureTableHeader *header;
    TextureTableEntry *entry;
    u32 i;

    cursor = base;
    header = (TextureTableHeader *)cursor;
    cursor += sizeof(TextureTableHeader);
    entry = (TextureTableEntry *)cursor;
    cursor += header->entry_count * sizeof(TextureTableEntry);
    for (i = 0; i < header->entry_count; i++) {
        cursor = Texture_UploadChunk((char *)(entry[i].offset + (int)base), upload);
    }

    return cursor;
}
