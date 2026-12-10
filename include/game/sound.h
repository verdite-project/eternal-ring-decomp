#ifndef ER_GAME_SOUND_H
#define ER_GAME_SOUND_H

#include "common.h"

s32 SoundDriver_Init(void);
void SoundDriver_ReleaseAll(void);
s32 SoundDriver_Remote(s32 blocking, ...);
s32 SoundDriver_StartUpload(s32 dest, s32 src, u32 size);
s32 SoundDriver_StepUpload(void);
void SoundDriver_EnableOutput(void);
void SoundDriver_SetMono(void);
void SoundDriver_SetStereo(void);
s32 SoundDriver_FindFreeVoice(void);
s32 SoundDriver_LoadVoiceFiles(s32 voice_id, char *header_name, char *sample_name, s32 voice_flags);
s32 SoundDriver_LoadVoice(s32 voice_id, s32 header_data, s32 header_size, s32 sample_data,
        s32 sample_size, s32 voice_flags);
s32 SoundDriver_LoadVoiceBuffered(s32 voice_id, s32 header_data, s32 header_size, s32 sample_data,
        s32 sample_size, s32 voice_flags);
s32 SoundDriver_BindIopVoice(s32 voice_id, s32 header_block, s32 header_size, s32 sample_block,
        s32 sample_size, s32 voice_flags);
s32 SoundDriver_ResendVoiceSamples(s32 voice_index, s32 channel);
s32 SoundDriver_MoveVoiceSamples(s32 voice_index, char channel, u32 spu_addr);
s32 SoundDriver_IsTransferDone(s32 channel);
s32 SoundDriver_FreeVoice(u32 voice_index);
s32 SoundDriver_FreeSampleBuffer(s32 voice_index);
s32 SoundDriver_CompactMemory(void);
s32 SoundDriver_SetVoiceAddress(u32 voice_index, s32 address);
void SoundDriver_SetVoicePriority(s32 voice_index, u8 priority);
void SoundDriver_SetVoiceMaxPolyphony(s32 voice_index, u8 max_voices);
s32 SoundDriver_SetVoiceVolume(u32 voice_index, s16 value);
s32 SoundDriver_SetVoiceMono(s32 voice_index);
s32 SoundDriver_SetVoiceStereo(s32 voice_index);
s32 SoundDriver_LoadSequenceFile(s32 bank_id, s32 voice_index, char *name);
s32 SoundDriver_LoadSequence(s32 bank_id, s32 voice_index, s32 data, s32 size);
s32 SoundDriver_BindIopSequence(s32 bank_id, s32 voice_index, s32 iop_heap, s32 size);
s32 SoundDriver_FreeSequence(s32 bank_index);
s32 SoundDriver_PlaySequence(u32 bank_index, s32 value);
s32 SoundDriver_IsSequencePlaying(u32 bank_index);
s32 SoundDriver_StopSequence(u32 bank_index);
s32 SoundDriver_PauseSequence(u32 bank_index);
s32 SoundDriver_ResumeSequence(u32 bank_index);
s32 SoundDriver_SetSequenceVolume(s32 bank_index, s16 value);
s32 SoundDriver_NoteOn(u32 slot, s32 voice_index, char channel, char program, char note,
        char volume, s16 bend, char pan);
s32 SoundDriver_NoteOff(u32 key_index);
s32 SoundDriver_SetNoteControl(s32 kind, u32 slot, s32 value);
s32 SoundDriver_ProgramChange(s32 voice_index, char first_value, char second_value);
s32 SoundDriver_FlushCommands(void);
s32 SoundDriver_OpenStreamFile(s32 stream, char *file_name, s32 value);
s32 SoundDriver_PlayStreamFile(s32 stream, char *file_name, s32 value);
s32 SoundDriver_SetStreamSector(s32 stream, s32 sector, s32 buffer_size);
s32 SoundDriver_AddReverb(s32 effect_flags, s16 depth_l, s16 depth_r, s16 delay, s16 feedback,
        s16 aux_level_l, s16 aux_level_r);
s32 SoundDriver_FreeReverb(u32 effect_index);
void SoundDriver_ApplyReverb(u32 effect_index);
s32 sound_ops_a_remote_stream_cmd(void);
s32 sound_ops_a_play_se_loop(s32 se_id, s32 packed_param);
s32 sound_ops_a_play_se_3d(s32 se_id, s32 packed_param, f32 *pos, f32 range);
void sound_ops_a_set_se_pos(s32 slot_index, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);
s32 sound_w41_i_step_load_bgm_pack(void);
void sound_w47_e_build_item_list(void);
void sound_w49_a_build_ring_list(s32 mode);
void sound_w49_i_draw_hline(s32 pos_x, s32 pos_y, s32 width, s32 alpha);
void func_00163CA8(void);
void func_00164120(void);
void func_001649F8(void);
s32 func_00165280(
        s32 param0, s32 param1, s32 param2, f32 param3, f32 param4, f32 param5, f32 param6);
void func_00164198(void);
s32 func_00165218(
        s32 param0, s32 param1, s32 param2, f32 param3, f32 param4, f32 param5, f32 param6);
s32 func_00164CA0(void);
s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
#endif
