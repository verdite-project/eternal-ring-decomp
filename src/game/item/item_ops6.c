#include "item/item_ops.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "sdk/libsdr.h"
#include "game/item.h"
#include "game/save.h"
#include "game/sound.h"

void Sound_ResetSpuAndReinit(void) {
    sceSdRemote(1, 0x8010, 0x800, 0xFCC);
    sceSdRemote(1, 0x8010, 0x801, 0xFCF);
    sceSdRemote(1, 0x8010, 0xF80, 0);
    sceSdRemote(1, 0x8010, 0x1080, 0);
    sceSdRemote(1, 0x8010, 0xF81, 0);
    sceSdRemote(1, 0x8010, 0x1081, 0);
    sceSdRemote(1, 0x8010, 0x980, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA80, 0x3FFF);
    sceSdRemote(1, 0x8010, 0x981, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA81, 0x3FFF);
    Sound_FreeExtraVoiceAndReset();
    SoundDriver_ReleaseAll();
    Sound_InitAudioSystem();
    Sound_LoadEffectVoiceBank();
    FlushCache(0);
    sceGsSyncV(0);
}

void Sound_PlayStreamedChunk(s32 table_row) {
    CdArchive_SeekSector(voice_stream_file.lsn + D_00330940[table_row][0]);
}

void Sound_StartStreamSlot(s32 table_row, s32 table_col) {
    /* The stream start reserves extra space in the frame. */
    u8 unused_buf[0x80];

    (void)unused_buf;
    if (sound_stream_active != 0) {
        SoundDriver_Remote(1, 0x3050, 1);
        SoundDriver_Remote(1, 0x3030, 1);
        sound_stream_active = 0;
    }

    SoundDriver_SetStreamSector(
            1, voice_stream_file.lsn + D_00330940[table_row][table_col], 0x10000);
    sound_stream_active = 1;
}
