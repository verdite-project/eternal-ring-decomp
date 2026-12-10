/* Sound: the state and interface of the EE fssnd sound driver layer (sound/sound.c): voices,
   sequences, reverb effect slots, command list DMA, and stream RPC calls. */
#ifndef ER_SOUND_SOUND_H
#define ER_SOUND_SOUND_H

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
    int stereo_header_block; /* 0x00 IOP block of the header, the stereo copy; 0 when free */
    int mono_header_block; /* 0x04 IOP block of the mono copy (driver command 0x1070 makes it) */
    int iop_heap; /* 0x08 IOP copy of the samples, 0 when freed */
    int sample_spu_addr; /* 0x0C where the samples are in sound memory */
    int header_size; /* 0x10 size of each header copy */
    int sample_size; /* 0x14 size of the block at iop_heap */
    s16 driver_voice_id; /* 0x18 the driver's id for the voice */
    char dma_channel; /* 0x1A the transfer channel of the samples (commands 0x80, 0x90) */
    char voice_flags; /* 0x1B flag sent with the voice load commands */
    int stereo_selected; /* 0x1C 1: the stereo copy is in use, 0: the mono one */
} SoundVoice;

/* SoundState.banks[4]: a sequence (the .sq data of a BGM, on the IOP) and the voice it plays */
typedef struct {
    int iop_heap; /* 0x00 IOP memory, 0 when freed */
    int iop_size; /* 0x04 the size of the data at iop_heap */
    int voice; /* 0x08 */
    int sequence_id; /* 0x0C the driver's id for the sequence */
} SoundBank;

/* 0x18 bytes of reverb settings, copied whole (byte-aligned) */
typedef struct {
    char bytes[0x18];
} SoundEffectParams;

/* SoundEffectParams field by field: the reverb settings SoundDriver_AddReverb stores (the layout of
   sceSdEffectAttr: core, mode, depth, delay, feedback) */
typedef struct {
    int core; /* 0x00 the SPU2 core; -1 when the slot is free */
    int mode; /* 0x04 the reverb mode, with 0x100 (clear the work area) added */
    s16 depth_l; /* 0x08 the left depth */
    s16 depth_r; /* 0x0A the right depth */
    int delay; /* 0x0C the reverb delay */
    int feedback; /* 0x10 the reverb feedback */
    s16 aux_level_l; /* 0x14 fifth reverb parameter, stored */
    s16 aux_level_r; /* 0x16 sixth reverb parameter, stored */
} SoundEffectFields;

/* sound_rpc_buffer: the record SoundDriver_Remote sends the sound driver; the reply lands on it */
typedef struct {
    void *self; /* 0x00 the record itself, then the driver's answer */
    int args[63]; /* 0x04 */
} SoundRpcRequest;

/* sound_upload: a block being sent to the IOP in pieces of 0x4000 bytes (SoundDriver_StartUpload, SoundDriver_StepUpload) */
typedef struct {
    int dest; /* 0x00 */
    int src; /* 0x04 */
    int remaining; /* 0x08 */
    int padded_size; /* 0x0C the piece's size rounded up to 16 */
    int piece_size; /* 0x10 */
    int dma_id; /* 0x14 */
    int active; /* 0x18 */
} SoundUpload;

/* sound_dma, sound_command_dma: the DMA descriptor handed to sceSifSetDma */
typedef struct {
    int src; /* 0x00 */
    int dest; /* 0x04 */
    int size; /* 0x08 */
    int mode; /* 0x0C */
} SoundDmaRequest;

/* SoundState.note_keys[n] with its signs: the note sounding in slot n (SoundDriver_NoteOn fills it) */
typedef struct {
    s8 voice; /* 0x00 index into SoundState.voices */
    u8 channel; /* 0x01 the MIDI channel of the note */
    u8 note; /* 0x02 the note number */
    s8 sounding; /* 0x03 1 while it sounds, -1 once stopped */
} SoundKey;

/* the sound driver state (sound_state_storage in sound/sound.c) */
typedef struct {
    SoundVoice voices[16]; /* 0x000 */
    SoundBank banks[4]; /* 0x200 */
    s8 note_keys
            [126]
            [4]; /* 0x240 the note slots, 4 bytes each (SoundKey): all -1 after SoundDriver_Init */
    char pad438[0x08];
    SoundEffectParams effects[4]; /* 0x440 stored reverb settings */
    SoundEffectParams effect; /* 0x4A0 the one sent to the driver last */
    void *load_addr; /* 0x4B8 first IOP heap load's address */
    int sample_area_start; /* 0x4BC where the samples start in sound memory */
    u32 spu_used_end; /* 0x4C0 end of the used sound memory */
    int dma_src; /* 0x4C4 */
    int iop_buffer; /* 0x4C8 the IOP buffer the streams are read into */
    int dma_dest; /* 0x4CC */
    s32 volume; /* 0x4D0 the volume the driver was last given */
    u16 stereo; /* 0x4D4 1 when stereo output is on (0 mutes the voices) */
    u16 active; /* 0x4D6 */
    char pad4D8[0x08]; /* the block in .bss is 0x4E0 bytes */
} SoundState;

/* shared COMMON filename buffer (0x01B7B900) */
extern char sound_rpc_file_name[];
#endif
