#include "common.h"
#include "game/core.h"
#include "item/item_w29_c.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/sound.h"
#include "sdk/eekernel.h"
#include "game/ui.h"

void item_w29_c_load_stage_data(void *dst_buf, s32 stage_id) {
    CdArchive_ReadEntry(stage_id + 0x320, dst_buf, 0, 1);
}

void item_w29_c_init_stage_model(ModelInstance *model, void *model_buf, s32 anim_slot) {
    /* Retail reserves this frame space while binding the model pack. */
    volatile u8 reserved[0x80];
    WeaponModelData *data;
    void *tex_data;

    (void)reserved;
    data = model_buf;
    player_render_work.model_data = data;
    tex_data = core_w28_a_bind_anim_pack_static(Model_ParseOmd(data->omd, model, 1), model);
    /* Texture storage doubles as a trail buffer once the upload completes. */
    weapon_trail_frames = tex_data;
    Texture_UploadTable(tex_data, 1);
    core_w29_a_set_packet_prim_bits(model, model->omd_packet_end, 0xC0000);
    model->scale[2] = 1.0f;
    model->scale[1] = 1.0f;
    model->scale[0] = 1.0f;
    player_render_work.accessory_id = (s8)anim_slot;
    ModelAnim_SelectClip(model, 0);
    Texture_SendTexFlush();
}

void Sound_LoadEffectVoiceBank(void) {
    /* The voice upload reserves one extra quadword in the frame. */
    volatile u8 reserved[0x10];
    ItemW29CVoicePack *pack;

    (void)reserved;
    pack = (ItemW29CVoicePack *)(((uptr)memory_main_pool_addr & 0xFFFFFF00U) + 0x100);
    CdArchive_ReadEntry(2, pack, 0, 1);
    FlushCache(0);
    bgm_driver_state->se_voice = SoundDriver_LoadVoice(4, (s32)((u8 *)pack + pack->header_offset),
            pack->header_size, (s32)((u8 *)pack + pack->sample_offset), pack->sample_size, 0);
    while (SoundDriver_StepUpload() == 0) {
    }

    while (SoundDriver_IsTransferDone(0) == 0) {
    }

    SoundDriver_ResendVoiceSamples(bgm_driver_state->se_voice, 0);
    while (SoundDriver_StepUpload() == 0) {
    }

    while (SoundDriver_IsTransferDone(0) == 0) {
    }

    bgm_driver_state->current_slot = -1;
    FlushCache(0);
    SoundDriver_FreeSampleBuffer(bgm_driver_state->se_voice);
    FlushCache(0);
}
