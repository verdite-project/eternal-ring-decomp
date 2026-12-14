#ifndef ER_GAME_SOUND_H
#define ER_GAME_SOUND_H

#include "common.h"

/* SoundDriver_Remote command bits: the reply is taken into a buffer; a buffer is sent with the command */
#define SOUND_COMMAND_REPLY 0x80000
#define SOUND_COMMAND_SENDS_BUFFER 0x40000
/* stream commands: the stream number (0 or 1) is added to the base */
#define SOUND_STREAM_OPEN_CMD 0x3000 /* opens the file named in the RPC buffer as the stream */
#define SOUND_STREAM_FILE_NAME_CMD 0x30A0 /* sends the stream the name of the file to play */
/* SoundEffectFields.mode bit: the reverb clears its work area */
#define SOUND_REVERB_MODE_CLEAR_WORK 0x100

/* a MIDI data byte: 7 bits, the low half of a 14-bit bend or value */
#define MIDI_DATA_MASK 0x7F

/* one of the 16 voices, SoundState.voices[n]: a header (two copies on the IOP) and its sample data
   (an IOP copy at iop_heap, sent on to sound memory at sample_spu_addr) */
typedef struct {
    s32 stereo_header_block; /* IOP block of the header, the stereo copy; 0 when free */
    s32 mono_header_block; /* IOP block of the mono copy (driver command 0x1070 makes it) */
    s32 iop_heap; /* IOP copy of the samples, 0 when freed */
    s32 sample_spu_addr; /* where the samples are in sound memory */
    s32 header_size; /* size of each header copy */
    s32 sample_size; /* size of the block at iop_heap */
    s16 driver_voice_id; /* the driver's id for the voice */
    s8 dma_channel; /* the transfer channel of the samples (commands 0x80, 0x90) */
    s8 voice_flags; /* flag sent with the voice load commands */
    s32 stereo_selected; /* 1: the stereo copy is in use, 0: the mono one */
} SoundVoice;

/* SoundState.banks[4]: a sequence (the .sq data of a BGM, on the IOP) and the voice it plays */
typedef struct {
    s32 iop_heap; /* IOP memory, 0 when freed */
    s32 iop_size; /* the size of the data at iop_heap */
    s32 voice;
    s32 sequence_id; /* the driver's id for the sequence */
} SoundBank;

/* 0x18 bytes of reverb settings, copied whole (byte-aligned) */
typedef struct {
    s8 bytes[0x18];
} SoundEffectParams;

/* SoundEffectParams field by field: the reverb settings SoundDriver_AddReverb stores (the layout of
   sceSdEffectAttr: core, mode, depth, delay, feedback) */
typedef struct {
    s32 core; /* the SPU2 core; -1 when the slot is free */
    s32 mode; /* the reverb mode, with 0x100 (clear the work area) added */
    s16 depth_l; /* the left depth */
    s16 depth_r; /* the right depth */
    s32 delay; /* the reverb delay */
    s32 feedback; /* the reverb feedback */
    s16 aux_level_l; /* fifth reverb parameter, stored */
    s16 aux_level_r; /* sixth reverb parameter, stored */
} SoundEffectFields;

/* sound_rpc_buffer: the record SoundDriver_Remote sends the sound driver; the reply lands on it */
typedef struct {
    void *self; /* the record itself, then the driver's answer */
    s32 args[63];
} SoundRpcRequest;

/* sound_upload: a block being sent to the IOP in pieces of 0x4000 bytes (SoundDriver_StartUpload, SoundDriver_StepUpload) */
typedef struct {
    s32 dest;
    s32 src;
    s32 remaining;
    s32 padded_size; /* the piece's size rounded up to 16 */
    s32 piece_size;
    s32 dma_id;
    s32 active;
} SoundUpload;

/* sound_dma, sound_command_dma: the DMA descriptor handed to sceSifSetDma */
typedef struct {
    s32 src;
    s32 dest;
    s32 size;
    s32 mode;
} SoundDmaRequest;

/* SoundState.note_keys[n] with its signs: the note sounding in slot n (SoundDriver_NoteOn fills it) */
typedef struct {
    s8 voice; /* index into SoundState.voices */
    u8 channel; /* the MIDI channel of the note */
    u8 note; /* the note number */
    s8 sounding; /* 1 while it sounds, -1 once stopped */
} SoundKey;

/* the sound driver state (sound_state_storage in sound/sound.c) */
typedef struct {
    SoundVoice voices[16];
    SoundBank banks[4];
    s8 note_keys[126]
                [4]; /* the note slots, 4 bytes each (SoundKey): all -1 after SoundDriver_Init */
    u8 pad_438[0x08];
    SoundEffectParams effects[4]; /* stored reverb settings */
    SoundEffectParams effect; /* the one sent to the driver last */
    void *load_addr; /* first IOP heap load's address */
    s32 sample_area_start; /* where the samples start in sound memory */
    u32 spu_used_end; /* end of the used sound memory */
    s32 dma_src;
    s32 iop_buffer; /* the IOP buffer the streams are read into */
    s32 *dma_dest;
    s32 volume; /* the volume the driver was last given */
    u16 stereo; /* 1 when stereo output is on (0 mutes the voices) */
    u16 active;
    u8 pad_4D8[0x08]; /* the block in .bss is 0x4E0 bytes */
} SoundState;

/* bgm_driver_state (bgm_driver_state_buf): the BGM sequences and the voice banks of the game's
   sound layer. current_slot is the sequence slot playing (-1: none), slot_active marks it. */
typedef struct {
    s32 slot_active[4];
    s32 voice_ids[4];
    s32 seq_ids[4]; /* -1 when the slot holds no sequence */
    s32 se_voice; /* the sound effect voice bank (item_w29_c_load_se_voice_bank) */
    s32 stage_se_voice; /* the stage sound effect voice bank (voice 5) */
    s32 reverb_slot;
    u8 pad_3C[0x24];
    s32 current_slot;
    s32 fade_step;
    s32 volume;
    s32 bgm_counter;
    s32 mode;
    u8 pad_74[0x0C];
} BgmDriverState;

/* the header of a BGM pack (Sound_QueueBgmPack) */
typedef struct {
    u32 pad_00;
    s32 mode;
    s32 header_offset;
    s32 sample_offset;
    s32 seq_offsets[4];
    u8 pad_20[0x08];
    s32 header_size;
    s32 sample_size;
    s32 seq_sizes[4];
} BgmPackHeader;

/* se_voice_slots[n]: one playing sound effect */
typedef struct {
    s8 active;
    s8 state;
    s8 pad_02;
    s8 flags;
    f32 *pos;
    f32 range;
    s16 sound_id;
    s16 volume;
    f32 local_pos[3];
    u8 pad_1C[0x04];
    s16 pad_20;
    s16 pad_22;
    s16 pad_24;
    s16 pad_26;
    s32 timer;
    s32 se_id;
    s16 playing;
    s16 pitch;
    s16 channel;
    s16 note_key;
    s16 program;
    s16 pan;
    s16 bend;
    u8 pad_3E[0x42];
} SeVoiceSlot;

/* a 4-byte tag ("abcd") the BGM loaders copy to the stack and never use */
typedef struct {
    u8 bytes[4];
} BgmTag;

/* what func_001768F0 works out for a sound at a point: the volume, pan and pitch bend
   (written as words; the callers read the low halves) */
typedef struct {
    u8 pad_00[0x04];
    u16 pan;
    u16 pad_06;
    u16 bend;
} SeSpatialResult;

extern BgmTag D_0035C1C0[];
extern BgmDriverState bgm_driver_state_buf;
extern SeVoiceSlot se_voice_slots[64];
extern SeVoiceSlot se_voice_scratch_slot;
extern s32 sound_stream_active;
extern s32 D_0035C1D0;
extern BgmDriverState *bgm_driver_state;
extern BgmPackHeader *bgm_pack_header;
/* CD read state words next to the read mode D_001F6BB0 (lui-addressed: part of a larger object) */
extern s32 D_001F6BB4[];
extern s32 D_001F6BBC[];
extern s32 bgm_load_step;
extern s32 bgm_pending_id;
extern s32 bgm_transfer_substep;
extern s32 bgm_voice_upload_substep;
extern BgmDriverState *bgm_driver_state_alt;
extern SeVoiceSlot *se_voice_scratch_ptr;
/* shared COMMON filename buffer (0x01B7B900) */
extern char sound_rpc_file_name[];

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
s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
void sound_ops_a_set_se_pos(s32 slot_index, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);
s32 sound_w41_i_step_load_bgm_pack(void);
void sound_w47_e_build_item_list(void);
void sound_w49_a_build_ring_list(s32 mode);
void Sound_UpdateBgm(void);
void Sound_StepBgmSlot(s32 step);
void Sound_LoadStageSeVoice(void);
void Sound_LoadStageBgm(void);
void Sound_FreeStageBanks(void);
void Sound_InitAudioNoReverb(void);
void Sound_FreeStageBgm(void);
void Sound_QueueBgmPack(s32 bgm_id, void *pack_buf);
void Sound_ApplyBgmVolume(void);
void Sound_UpdateSeVoices(void);
s32 func_001768F0(Camera *camera, f32 *pos, f32 range, s32 sound_id, SeSpatialResult *out_spatial);
s32 Sound_PlaySeLoopAtPoint(
        s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);
void func_00164198(void);
s32 Sound_PlaySeAtPoint(
        s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);
s32 Sound_StartSeVoice(void);
s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
#endif
