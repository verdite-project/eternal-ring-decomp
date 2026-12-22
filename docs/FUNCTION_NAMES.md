# Function names

The name and certainty of every named game function, and the evidence for it. This file is the
only place certainty is kept: function names in the code carry no suffix. Every change of name or
certainty is logged under [Change log](#change-log) with its evidence. `tools/rename.py` makes
the change in the code and here in one step.

## Certainty

How sure the name is accurate and representative:

| certainty | meaning | functions |
| ---: | --- | ---: |
| 3 | clear evidence in the function itself (strings, SDK calls, an unambiguous body) | 365 |
| 2 | supported by its callers and callees, or by the game data its body reads | 461 |
| 1 | subsystem clear, exact role guessed | 119 |
| 0 | best guess | 1726 |

Evidence is what this repository's code and the retail disc show. A name shared with another
game's decompilation is a lead, not evidence. A function without a supported name keeps its
`func_<ADDR>` placeholder and has no row here.

Names carried over from the handover start at certainty 0 until their evidence is reviewed.
Many still carry a work-batch or file label (`core_w44_b_...`); `tools/lint.py` counts those.

## Renaming a function

    tools/rename.py OLD NEW --certainty N --evidence "one sentence from this repository's code or the disc"

renames the function as a whole identifier in `src/`, `include/` and `config/symbol_addrs.txt`
(adding it there if OLD was a `func_<ADDR>` placeholder), updates its row below, adds a change-log
row and lists the places in `docs/` and in comments that still mention the old name. Then
rebuild and run the gate. A certainty change without a rename is the same command with NEW = OLD.

## Change log

| date | address | change | evidence |
| --- | --- | --- | --- |
| 2026-12-10 | `001CA170` | `TextLog_LoadFont` 0 -> `TextLog_LoadFont` 3 | Uploads the unit's 256x128 4-bit font image and its 8x2 palette with sceGsExecLoadImage, then sends a GIF packet over DMA channel 2. |
| 2026-12-10 | `001CA370` | `TextLog_SetWindow` 0 -> `TextLog_SetWindow` 3 | Stores left/top/width/height/depth of the text window from its arguments, resets the colour to white and empties the text buffer. |
| 2026-12-10 | `001CA408` | `TextLog_PutChar` 0 -> `TextLog_PutChar` 3 | Writes one sprite (two corners with UV from the character code, colour and position) into the text packet and advances it. |
| 2026-12-10 | `001CA4F0` | `TextLog_SendGsRegs` 0 -> `TextLog_SendGsRegs` 3 | Builds an A+D GIF packet of TEX0 (font and palette base), TEX1, PABE, ALPHA and other GS registers and sends it over DMA channel 2. |
| 2026-12-10 | `001CA630` | `TextLog_AppendV` 0 -> `TextLog_AppendV` 3 | vsprintf into a local buffer, then memcpy onto the end of the 0x800-byte log text, clipped at its size. |
| 2026-12-10 | `001CA6B0` | `TextLog_Printf` 0 -> `TextLog_Printf` 3 | Varargs wrapper: va_start and a call to TextLog_AppendV with the format. |
| 2026-12-10 | `001CA6E8` | `TextLog_Flush` 0 -> `TextLog_Flush` 3 | Walks the log text, places each character with TextLog_PutChar (newline and wrap at the window), sends the sprite packet and empties the log. |
| 2026-12-10 | `001CA8B0` | `TextLog_SetColor` 0 -> `TextLog_SetColor` 3 | Copies three ints from its argument into the log's red, green and blue. |
| 2026-12-10 | `001014A8` | `GamePad_Init` 0 -> `GamePad_Init` 3 | Calls Pad_Init(0) and Pad_OpenPort(0, 0), sets pad_enabled and zeroes the game's pad report and button words. |
| 2026-12-10 | `001CA8D8` | `Pad_Read` 0 -> `Pad_Read` 3 | Calls scePadRead into a local report and, when its status is 0, stores it with the held bits inverted; returns -1 when the pad type changed. |
| 2026-12-10 | `001CA9A8` | `Pad_StepRepeat` 0 -> `Pad_StepRepeat` 3 | For each of the 16 buttons in repeat_mask, sets its repeated bit on the press and again each time its countdown (delay, then interval) runs out. |
| 2026-12-10 | `001CAA58` | `Pad_Init` 0 -> `Pad_Init` 3 | Resets every pad slot's phase, mode and repeat state and returns scePadInit(mode). |
| 2026-12-10 | `001CAAC0` | `Pad_OpenPort` 0 -> `Pad_OpenPort` 3 | Marks the port/slot open and returns scePadPortOpen with the slot's DMA buffer. |
| 2026-12-10 | `001CAB10` | `Pad_Update` 0 -> `Pad_Update` 3 | Per open port and slot: scePadGetState/GetReqState, the identify/mode-switch/actuator-align state machine (scePadInfoMode, SetMainMode, EnterPressMode, SetActAlign), reading and edge detection. |
| 2026-12-10 | `001CB218` | `Pad_GetState` 0 -> `Pad_GetState` 3 | Returns the slot's last scePadGetState result. |
| 2026-12-10 | `001CB240` | `Pad_GetRequestState` 0 -> `Pad_GetRequestState` 3 | Returns the slot's last scePadGetReqState result. |
| 2026-12-10 | `001CB268` | `Pad_GetReport` 0 -> `Pad_GetReport` 3 | Returns the address of the slot's report. |
| 2026-12-10 | `001CB288` | `Pad_GetButtons` 0 -> `Pad_GetButtons` 3 | Returns the slot report's held buttons. |
| 2026-12-10 | `001CB2B0` | `Pad_GetPressed` 0 -> `Pad_GetPressed` 3 | Returns the slot report's newly pressed buttons. |
| 2026-12-10 | `001CB2D8` | `Pad_GetRepeated` 0 -> `Pad_GetRepeated` 3 | Returns the slot report's auto-repeated buttons. |
| 2026-12-10 | `001CB300` | `Pad_SetRepeat` 0 -> `Pad_SetRepeat` 3 | Adds the buttons to the slot's repeat mask and sets delay and interval for each of them. |
| 2026-12-10 | `001CB388` | `Pad_ClearRepeat` 0 -> `Pad_ClearRepeat` 3 | Clears the buttons from the slot's repeat mask. |
| 2026-12-10 | `001CB3C0` | `Pad_SetActuators` 0 -> `Pad_SetActuators` 3 | Copies six actuator bytes into the slot (sent with scePadSetActDirect by Pad_Update). |
| 2026-12-10 | `001CB410` | `Pad_SetRumble` 0 -> `Pad_SetRumble` 3 | Sets actuator 0 (the small motor) on when power is non-zero and actuator 1 (the large motor) to power. |
| 2026-12-10 | `001CB450` | `Pad_RequestDigital` 0 -> `Pad_RequestDigital` 3 | Sets the slot's requested mode to digital with the lock flag. |
| 2026-12-10 | `001CB478` | `Pad_RequestAnalog` 0 -> `Pad_RequestAnalog` 3 | When the pad can switch modes, sets its requested mode to analog with the lock flag and returns TRUE. |
| 2026-12-10 | `001CB4C0` | `Pad_RequestPressure` 0 -> `Pad_RequestPressure` 3 | When the pad has pressure-sensitive buttons, sets its requested mode to pressure and returns TRUE. |
| 2026-12-10 | `001CB500` | `Pad_GetMode` 0 -> `Pad_GetMode` 3 | Returns the slot's current mode. |
| 2026-12-10 | `00111480` | `Vec_Distance3D` 0 -> `Vec_Distance3D` 3 | sqrtf of the squared x, y and z of the difference of its two vectors. |
| 2026-12-10 | `001114E8` | `Vec_DistanceXZ` 0 -> `Vec_DistanceXZ` 3 | sqrtf of the squared x and z of the difference of its two vectors. |
| 2026-12-10 | `00111548` | `Vec_AngleXZ` 0 -> `Vec_AngleXZ` 3 | atan2f(dx, dz) of the difference of its two vectors: the heading in the ground plane. |
| 2026-12-10 | `00111578` | `Vec_AnglePitch` 0 -> `Vec_AnglePitch` 3 | atan2f(dy, horizontal distance) of the difference of its two vectors. |
| 2026-12-10 | `001115E0` | `Math_StepTowardZero` 0 -> `Math_StepToward` 3 | Adds 0.01 to *value when it is below the target and subtracts 0.01 otherwise: one step toward the target, not toward zero. |
| 2026-12-10 | `00111620` | `Vu0_SetModelMatrix` 0 -> `Vu0_ProjectWorldToScreen` 3 | Loads world_view_matrix with Vu0_LoadMatrix and projects its point to a screen position with Vu0_ProjectToScreen; it sets no model matrix. |
| 2026-12-10 | `00111660` | `Actor_SelectBestSlot` 0 -> `Actor_SelectBestSlot` 1 | Returns the index of the largest of the seven s16 scores its record points at; what the scores and the chosen slot are is not shown. |
| 2026-12-10 | `001C9B18` | `Vector_Copy` 0 -> `Vector_Copy` 3 | One lq/sq quadword copy from src to dst. |
| 2026-12-10 | `001C9B28` | `Vector_CopyQuadword` 0 -> `Vector_CopyQuadword` 3 | One lq/sq quadword copy from src to dst, a second copy of Vector_Copy. |
| 2026-12-10 | `001C9B38` | `Vu0_LoadMatrix` 0 -> `Vu0_LoadMatrix` 3 | lqc2 of four rows into vf1-vf4, the matrix the projection functions of the unit multiply by. |
| 2026-12-10 | `001C9B50` | `Vu0_LoadLightDirections` 0 -> `Vu0_LoadLightDirections` 2 | lqc2 of three rows into vf5-vf7, which Vu0_LightColor multiplies the normal by and clamps at zero (the light directions). |
| 2026-12-10 | `001C9B60` | `Vu0_LoadLightColors` 0 -> `Vu0_LoadLightColors` 2 | lqc2 of four rows into vf8-vf11, which Vu0_LightColor weights by the light amounts and adds as ambient (the light colors). |
| 2026-12-10 | `001C9B78` | `Vu0_LoadFogTerms` 0 -> `Vu0_LoadFogTerms` 2 | lqc2 of two vectors into vf12 and vf13, from which the fog projections build w as vf12.w + vf13.w / w. |
| 2026-12-10 | `001C9B88` | `Vu0_ProjectToScreen` 0 -> `Vu0_ProjectToScreen` 3 | Point times the vf1-vf4 matrix, divided by w (vdiv/vmulq) and converted with vftoi4: a screen position in 12.4 fixed point. |
| 2026-12-10 | `001C9BF0` | `Vu0_ProjectToScreenFog` 0 -> `Vu0_ProjectToScreenFog` 3 | Vu0_ProjectToScreen whose w is vf12.w + vf13.w / w (the fog value). |
| 2026-12-10 | `001C9C58` | `Vu0_ProjectToScreen3` 0 -> `Vu0_ProjectToScreen3` 3 | The Vu0_ProjectToScreen sequence for three points and three outputs, interleaved. |
| 2026-12-10 | `001C9D00` | `Vu0_ProjectToScreenFog3` 0 -> `Vu0_ProjectToScreenFog3` 3 | The Vu0_ProjectToScreenFog sequence for three points and three outputs, interleaved. |
| 2026-12-10 | `001C9DB0` | `Vu0_LightColor` 0 -> `Vu0_LightColor` 3 | Normal times vf5-vf7 clamped at zero (vmaxx), times vf8-vf11 plus ambient, times the vertex colour, vftoi0 into the output. |
| 2026-12-10 | `001C9E28` | `Vu0_LightColor3` 0 -> `Vu0_LightColor3` 3 | The Vu0_LightColor sequence for three normals and colours, interleaved. |
| 2026-12-10 | `001C9EE8` | `Matrix_Multiply` 0 -> `Matrix_Multiply` 3 | Four vmulax/vmadday/vmaddaz/vmaddw column products: dst = matrix * src for 4x4 matrices. |
| 2026-12-10 | `001C9F60` | `Vector_ApplyMatrix` 0 -> `Vector_ApplyMatrix` 3 | One vmulax/vmadday/vmaddaz/vmaddw product: dst = matrix * src, four components. |
| 2026-12-10 | `001C9F90` | `Vector_MultiplyComponents` 0 -> `Vector_MultiplyComponents` 3 | vmul.xyzw of the two vectors. |
| 2026-12-10 | `001C9FA8` | `Vector_ToFixed4` 0 -> `Vector_ToFixed4` 3 | vftoi4.xyzw: floats to integers with 4 fraction bits. |
| 2026-12-10 | `001C9FB8` | `Vector_ToInt` 0 -> `Vector_ToInt` 3 | vftoi0.xyzw: floats to integers. |
| 2026-12-10 | `001C9FC8` | `Vector_FromFixed4` 0 -> `Vector_FromFixed4` 3 | vitof4.xyzw: integers with 4 fraction bits to floats. |
| 2026-12-10 | `001C9FD8` | `Vector_FromInt` 0 -> `Vector_FromInt` 3 | vitof0.xyzw: integers to floats. |
| 2026-12-10 | `001C9FE8` | `Vector_Add` 0 -> `Vector_Add` 3 | vadd.xyz of the two vectors. |
| 2026-12-10 | `001CA000` | `Vector_Add4` 0 -> `Vector_Add4` 3 | vadd.xyzw of the two vectors. |
| 2026-12-10 | `001CA018` | `Vector_Subtract` 0 -> `Vector_Subtract` 3 | vsub.xyz of the two vectors. |
| 2026-12-10 | `001CA030` | `Vector_Subtract4` 0 -> `Vector_Subtract4` 3 | vsub.xyzw of the two vectors. |
| 2026-12-10 | `001CA048` | `Vector_Scale` 0 -> `Vector_Scale` 3 | vmulx.xyz of the vector by the float moved into a VU0 register. |
| 2026-12-10 | `001CA060` | `Vector_Scale4` 0 -> `Vector_Scale4` 3 | vmulx.xyzw of the vector by the float moved into a VU0 register. |
| 2026-12-10 | `001CA078` | `Vector_Cross` 0 -> `Vector_Cross` 3 | vopmula/vopmsub: the cross product of the two vectors. |
| 2026-12-10 | `001CA090` | `Vector_WeightedSum4` 0 -> `Vector_WeightedSum4` 3 | vmulax/vmadday/vmaddaz/vmaddw.xyz of four vectors by the four components of weights. |
| 2026-12-10 | `001CA0C0` | `Vector_Normalize` 0 -> `Vector_Normalize` 3 | Squared length, vsqrt, then 1 / length with vdiv and a multiply: the x, y, z of src scaled to length 1. |
| 2026-12-10 | `001CB528` | `SoundDriver_Init` 0 -> `SoundDriver_Init` 3 | body (SDK calls and driver command ids): Starts the sound driver: binds its RPC service on the IOP, then resets the driver state, |
| 2026-12-10 | `001CB750` | `SoundDriver_ReleaseAll` 0 -> `SoundDriver_ReleaseAll` 2 | body (SDK calls and driver command ids): Turns the sound output off, stops both streams (command 0x3030), frees every sequence and voice and |
| 2026-12-10 | `001CB808` | `SoundDriver_Remote` 0 -> `SoundDriver_Remote` 3 | body (SDK calls and driver command ids): Sends a command and its arguments to the sound driver on the IOP (fssnd_Remote) and returns the |
| 2026-12-10 | `001CB918` | `SoundDriver_StartUpload` 0 -> `SoundDriver_StartUpload` 3 | body (SDK calls and driver command ids): Starts sending size bytes at src to dest in IOP memory, 0x4000 bytes at a time (SoundDriver_StepUpload |
| 2026-12-10 | `001CBA08` | `SoundDriver_StepUpload` 0 -> `SoundDriver_StepUpload` 3 | body (SDK calls and driver command ids): Keeps the upload SoundDriver_StartUpload started going: once the piece in flight has arrived it is |
| 2026-12-10 | `001CBB48` | `SoundDriver_EnableOutput` 0 -> `SoundDriver_EnableOutput` 3 | body (SDK calls and driver command ids): Turns the sound output on, once. |
| 2026-12-10 | `001CBB88` | `SoundDriver_DisableOutput` 0 -> `SoundDriver_DisableOutput` 3 | body (SDK calls and driver command ids): Turns the sound output off if it is on. |
| 2026-12-10 | `001CBBC0` | `SoundDriver_SetMono` 0 -> `SoundDriver_SetMono` 2 | body (SDK calls and driver command ids): Mono output (the sound option): tells the driver (command 0xC0, 0) and switches every loaded voice |
| 2026-12-10 | `001CBD00` | `SoundDriver_SetStereo` 0 -> `SoundDriver_SetStereo` 2 | body (SDK calls and driver command ids): Stereo output (the sound option): tells the driver (command 0xC0, 1) and switches every loaded voice |
| 2026-12-10 | `001CBE48` | `SoundDriver_FindFreeVoice` 0 -> `SoundDriver_FindFreeVoice` 3 | body (SDK calls and driver command ids): The index of the first free voice, or -1 when all 16 are taken. |
| 2026-12-10 | `001CC0C8` | `SoundDriver_LoadVoice` 0 -> `SoundDriver_LoadVoice` 2 | body (SDK calls and driver command ids): Loads a voice from memory: header data to its two IOP blocks, sample data to sound memory. |
| 2026-12-10 | `001CC348` | `SoundDriver_LoadVoiceBuffered` 0 -> `SoundDriver_LoadVoiceBuffered` 2 | body (SDK calls and driver command ids): Loads a voice from memory like SoundDriver_LoadVoice, but sends the sample data through a temporary |
| 2026-12-10 | `001CC6A0` | `SoundDriver_BindIopVoice` 0 -> `SoundDriver_BindIopVoice` 2 | body (SDK calls and driver command ids): Sets up a free voice from data that is already on the IOP: its first header block and its |
| 2026-12-10 | `001CC848` | `SoundDriver_ResendVoiceSamples` 0 -> `SoundDriver_ResendVoiceSamples` 2 | body (SDK calls and driver command ids): Sets a voice's transfer channel and sends its samples from the IOP copy to sound memory again; |
| 2026-12-10 | `001CC8B0` | `SoundDriver_MoveVoiceSamples` 0 -> `SoundDriver_MoveVoiceSamples` 2 | body (SDK calls and driver command ids): Moves a voice's samples to spu_addr in sound memory (sent again from the IOP copy over channel) and |
| 2026-12-10 | `001CC988` | `SoundDriver_IsTransferDone` 0 -> `SoundDriver_IsTransferDone` 2 | body (SDK calls and driver command ids): Asks the driver (command 0x80 without waiting) whether the sample transfer on a channel has finished; |
| 2026-12-10 | `001CC9B0` | `SoundDriver_FreeVoice` 0 -> `SoundDriver_FreeVoice` 2 | body (SDK calls and driver command ids): Frees a voice: its IOP sample copy and both header copies, then finds the end of the used sound memory |
| 2026-12-10 | `001CCAB0` | `SoundDriver_FreeSampleBuffer` 0 -> `SoundDriver_FreeSampleBuffer` 2 | body (SDK calls and driver command ids): Frees the IOP copy of a voice's samples, which is no longer needed once they are in sound memory; |
| 2026-12-10 | `001CCB08` | `SoundDriver_CompactMemory` 0 -> `SoundDriver_CompactMemory` 2 | body (SDK calls and driver command ids): Packs sound memory: sorts the voices by where their sample data sits, moves each one down |
| 2026-12-10 | `001CCD98` | `SoundDriver_SetVoiceAddress` 0 -> `SoundDriver_SetVoiceAddress` 2 | body (SDK calls and driver command ids): Sets where in sound memory a voice's data goes. |
| 2026-12-10 | `001CCDC0` | `SoundDriver_SetVoicePriority` 0 -> `SoundDriver_SetVoicePriority` 2 | body (SDK calls and driver command ids): Sets the priority of a voice's synth port (command 0x1040). |
| 2026-12-10 | `001CCDE0` | `SoundDriver_SetVoiceMaxPolyphony` 0 -> `SoundDriver_SetVoiceMaxPolyphony` 2 | body (SDK calls and driver command ids): Sets how many SPU2 voices a voice's synth port may sound at once (command 0x1050). |
| 2026-12-10 | `001CCE00` | `SoundDriver_SetVoiceVolume` 0 -> `SoundDriver_SetVoiceVolume` 2 | body (SDK calls and driver command ids): Sets a voice's volume (command 0x1060). 0, or -1 for a bad index or a free voice. |
| 2026-12-10 | `001CCE58` | `SoundDriver_SetVoiceMono` 0 -> `SoundDriver_SetVoiceMono` 2 | body (SDK calls and driver command ids): SoundDriver_SetMono for one voice and the sequences that play it: output off while the voice is |
| 2026-12-10 | `001CCF60` | `SoundDriver_SetVoiceStereo` 0 -> `SoundDriver_SetVoiceStereo` 2 | body (SDK calls and driver command ids): SoundDriver_SetStereo for one voice and the sequences that play it. 0, or -1 if the driver refused. |
| 2026-12-10 | `001CD068` | `SoundDriver_LoadSequenceFile` 0 -> `SoundDriver_LoadSequenceFile` 2 | body (SDK calls and driver command ids): Loads a sequence file to the IOP and hands it to the driver with the voice it plays (commands 0x1010, |
| 2026-12-10 | `001CD1D0` | `SoundDriver_LoadSequence` 0 -> `SoundDriver_LoadSequence` 2 | body (SDK calls and driver command ids): Loads a sequence from memory into the first free of the four sequence slots: allocates IOP memory for |
| 2026-12-10 | `001CD360` | `SoundDriver_BindIopSequence` 0 -> `SoundDriver_BindIopSequence` 2 | body (SDK calls and driver command ids): Takes the first free sequence slot for sequence data already in IOP memory and hands it and its voice |
| 2026-12-10 | `001CD468` | `SoundDriver_FreeSequence` 0 -> `SoundDriver_FreeSequence` 2 | body (SDK calls and driver command ids): Frees a sequence's IOP memory; 0, or -1 if it held none or the free failed. |
| 2026-12-10 | `001CD4C8` | `SoundDriver_PlaySequence` 0 -> `SoundDriver_PlaySequence` 2 | body (SDK calls and driver command ids): Starts a sequence playing (command 0x2030). 0, or -1 with the output off, a bad index or an empty slot. |
| 2026-12-10 | `001CD530` | `SoundDriver_IsSequencePlaying` 0 -> `SoundDriver_IsSequencePlaying` 2 | body (SDK calls and driver command ids): Whether a sequence is playing (command 0x2010); -1 for a bad index. |
| 2026-12-10 | `001CD570` | `SoundDriver_StopSequence` 0 -> `SoundDriver_StopSequence` 2 | body (SDK calls and driver command ids): Stops a sequence (command 0x2040). 0, or -1 for a bad index or an empty slot. |
| 2026-12-10 | `001CD5C8` | `SoundDriver_PauseSequence` 0 -> `SoundDriver_PauseSequence` 2 | body (SDK calls and driver command ids): Pauses a sequence (command 0x2050). 0, or -1 for a bad index, an empty slot or a refusal. |
| 2026-12-10 | `001CD620` | `SoundDriver_ResumeSequence` 0 -> `SoundDriver_ResumeSequence` 2 | body (SDK calls and driver command ids): Resumes a paused sequence (command 0x2060). 0, or -1 with the output off, a bad index, an empty slot or a refusal. |
| 2026-12-10 | `001CD680` | `SoundDriver_SetSequenceVolume` 0 -> `SoundDriver_SetSequenceVolume` 2 | body (SDK calls and driver command ids): Sets a sequence's volume (command 0x1060). |
| 2026-12-10 | `001CD6B8` | `SoundDriver_NoteOn` 0 -> `SoundDriver_NoteOn` 2 | body (SDK calls and driver command ids): Starts a note in slot `slot` on a voice: queues, in the command list SoundDriver_FlushCommands sends, |
| 2026-12-10 | `001CD8D8` | `SoundDriver_NoteOff` 0 -> `SoundDriver_NoteOff` 2 | body (SDK calls and driver command ids): Ends the note in a slot: queues its note command with velocity 0 and marks the slot stopped. |
| 2026-12-10 | `001CD9C8` | `SoundDriver_SetNoteControl` 0 -> `SoundDriver_SetNoteControl` 2 | body (SDK calls and driver command ids): Changes the note in slot `slot`: queues a 10-byte command, kind 0 its volume, 1 its pan (0x3F with mono |
| 2026-12-10 | `001CDB60` | `SoundDriver_ProgramChange` 0 -> `SoundDriver_ProgramChange` 2 | body (SDK calls and driver command ids): Queues a program change (0xC0 + channel, program) for a voice. 0; -1: output off, -2: the list is full. |
| 2026-12-10 | `001CDC08` | `SoundDriver_FlushCommands` 0 -> `SoundDriver_FlushCommands` 2 | body (SDK calls and driver command ids): Sends the queued note commands (sound_command_list, its byte count first) to the driver's buffer on the |
| 2026-12-10 | `001CDCE0` | `SoundDriver_OpenStreamFile` 0 -> `SoundDriver_OpenStreamFile` 2 | body (SDK calls and driver command ids): Opens a file as stream `stream & 1` (command 0x3000 with the file name), then gives the stream its |
| 2026-12-10 | `001CDDA0` | `SoundDriver_PlayStreamFile` 0 -> `SoundDriver_PlayStreamFile` 2 | body (SDK calls and driver command ids): Starts a stream (command 0x3040) and sends it the name of the file to play (command 0x30A0 + stream); |
| 2026-12-10 | `001CDE58` | `SoundDriver_SetStreamSector` 0 -> `SoundDriver_SetStreamSector` 2 | body (SDK calls and driver command ids): Sets a stream to play straight from the disc (command 0x30C0). Returns the stream, or -1 on failure. |
| 2026-12-10 | `001CDEA0` | `SoundDriver_AddReverb` 0 -> `SoundDriver_AddReverb` 2 | body (SDK calls and driver command ids): Stores reverb settings (mode, depths, delay, feedback) for SPU2 core 1 in the first free of the four |
| 2026-12-10 | `001CDF78` | `SoundDriver_FreeReverb` 0 -> `SoundDriver_FreeReverb` 2 | body (SDK calls and driver command ids): Frees a reverb slot; 0, or -1 for a bad index or a free slot. |
| 2026-12-10 | `001CDFD0` | `SoundDriver_ApplyReverb` 0 -> `SoundDriver_ApplyReverb` 2 | body (SDK calls and driver command ids): Sends the settings of a reverb slot to the driver (command 0x40070), waiting for the call. |
| 2026-12-10 | `001CE038` | `SoundDriver_GetFileSize` 0 -> `SoundDriver_GetFileSize` 3 | body (SDK calls and driver command ids): Opens the file (retrying until it works), takes its size, and rounds it up to a multiple of 64. |
| 2026-12-10 | `001CE0D8` | `SoundDriver_LoadIopFile` 0 -> `SoundDriver_LoadIopFile` 3 | body (SDK calls and driver command ids): Loads a file into IOP memory at addr (sceSifLoadIopHeap, retried until it works) and remembers the |
| 2026-12-10 | `001CBE90` | `SoundDriver_LoadVoiceFiles` 0 -> `SoundDriver_LoadVoiceFiles` 2 | body (SDK calls and driver command ids): Loads a voice from files: the header file to its two IOP blocks and, if one is named, the sample file. |
| 2026-12-10 | `0012FA18` | `func_0012FA18` - -> `Actor_PlaySfxRange` 3 | plays the actor sound sfx_ids[16 + index] with its packed parameter pair sfx_params[index] at the actor position through sound_ops_a_play_se_3d, with the range the caller gives |
| 2026-12-10 | `001373E0` | `func_001373E0` - -> `Stalker_Init` 2 | sets the stalker update and damage callbacks (model_behav_stalk_update, model_behav_stalk_on_damage), push scale 0.2 and queues the stalker idle step |
| 2026-12-10 | `001374C8` | `func_001374C8` - -> `Stalker_MeleeAttack` 2 | plays attack animation 9 once, its swing sound at frame 35 and applies one hit between frames 30 and 85 (hit_flag), then hands over to the distance-band step handlers |
| 2026-12-10 | `001379A0` | `func_001379A0` - -> `Sentinel_Init` 2 | installs the sentinel callbacks (model_behav_sentinel_update, _clear_beam, _on_damage, _on_death, model_w46_i_sentinel_on_alert), clears its beam and work state and queues model_behav_sentinel_idle |
| 2026-12-10 | `001359C0` | `func_001359C0` - -> `ModelCombat_Init` 2 | installs the model_combat callbacks (pause, update_a/b, on_hit, evade_check), sight range 5000 squared and push scale 0.4, sets bone channel mask 2 on bones 3-15 and queues model_combat_idle |
| 2026-12-10 | `00132CA0` | `func_00132CA0` - -> `DebugMode_Update` 2 | on_update installed by entity_w48_i_init_debug_mode; keeps health at 30000 each frame, then runs the step handler |
| 2026-12-10 | `00158F18` | `func_00158F18` - -> `Particle_StepTowardGoal` 3 | Moves pos a thirtieth of the way to the goal in its work area each call and spins rot[2] by 0.1, wrapped to -PI..PI. |
| 2026-12-10 | `00158FC8` | `func_00158FC8` - -> `Particle_InitMotion` 2 | Sets a 60-frame timer, resets the colour to 128 grey and fills the motion area (speed, accel and spin from scale/rot[2], cos/sin of rot[0] and rot[1]) that Particle_UpdateMotion reads. |
| 2026-12-10 | `00159070` | `func_00159070` - -> `Particle_UpdateMotion` 2 | Moves pos along the pitch/yaw direction by speed, adds accel to speed and spin to rot[2], grows scale with age and darkens the colour after frame 30 of 60. |
| 2026-12-10 | `00159578` | `func_00159578` - -> `Particle_InitMotionKeepColor` 2 | Particle_InitMotion without the colour reset: 60-frame timer and the motion area (speed, accel, spin, cos/sin of pitch and yaw) from scale and rot. |
| 2026-12-10 | `00159830` | `func_00159830` - -> `Particle_InitColorFade` 2 | Sets the timer to duration and turns the target colour in the work area into a per-frame step over the frames from duration to fade_start. |
| 2026-12-10 | `00152980` | `func_00152980` - -> `Orb_Init` 2 | effect_orb_enter queues it as the first step; it installs the orb update, hit, child-hit and damage handlers, clears the linked bone effect and picks the first mode with effect_orb_choose_mode. |
| 2026-12-10 | `00158480` | `func_00158480` - -> `shockwave_spawn` 2 | takes the first free entry of the 32-entry shockwave pool (D_00205B70, run by shockwave_update_all), fills type, position, direction, strength, radius and duration, calls the type init from D_003306D8 and returns the entry (NULL when full) |
| 2026-12-10 | `001570F8` | `func_001570F8` - -> `enemy_wyvern_aim_body_chain` 1 | the wyvern update (on_update set by func_00155CA8) fills seven points from bones 13-18 at ground height and passes them here; it aims bones 12-18 one after another, each from its parent bone, at the point mirrored through the bone, with per-bone limits and rates, rebuilding each bone matrix |
| 2026-12-10 | `00158480` | `shockwave_spawn` 2 -> `Shockwave_Spawn` 2 | takes the first free entry of the 32-entry shockwave pool (D_00205B70, run by shockwave_update_all), fills type, position, direction, strength, radius and duration, calls the type init from D_003306D8 and returns the entry (NULL when full) |
| 2026-12-10 | `001570F8` | `enemy_wyvern_aim_body_chain` 1 -> `Wyvern_AimBodyChain` 1 | the wyvern update (on_update set by func_00155CA8) fills seven points from bones 13-18 at ground height and passes them here; it aims bones 12-18 one after another, each from its parent bone, at the point mirrored through the bone, with per-bone limits and rates, rebuilding each bone matrix |
| 2026-12-10 | `001313A8` | `func_001313A8` - -> `Actor_FindRoot` 3 | Returns NULL for NULL, otherwise follows ctrl->parent until an actor without a parent and returns that actor |
| 2026-12-10 | `0015BAA8` | `func_0015BAA8` - -> `Particle_InitChain` 2 | init callback of particle kind 28, whose update spawns kind 28 again one segment further along the stored pitch with segments_left - 1; it saves the pitch and sets the turn window |
| 2026-12-10 | `0015BE00` | `func_0015BE00` - -> `Particle_PickChainTurn` 2 | draws the next segment pitch and yaw of a chain particle within the spread, wraps them to -PI..PI and pulls a turn inside the turn window halfway back to the previous angle; called by the chain update before it spawns the next segment |
| 2026-12-10 | `0015C020` | `func_0015C020` - -> `Particle_InitDrop` 2 | init callback of particle kind 29: clears the frame count and sets the horizontal velocity from speed, pitch and yaw; its update falls to the floor height and spawns the burst |
| 2026-12-10 | `00159E88` | `func_00159E88` - -> `Particle_InitFlyFade` 2 | kind 13 init: sets the sin_cos_table pitch and yaw indexes, flips rot[0], sets timer and the colour step over the fade span |
| 2026-12-10 | `0015A440` | `func_0015A440` - -> `Particle_InitSpinGrow` 2 | kind 16 init: growth per frame from scale[0] to scale[1] over the duration, timer, colour step |
| 2026-12-10 | `0015ACF8` | `func_0015ACF8` - -> `Particle_InitFlyGrow` 2 | kind 20 init: pitch and yaw indexes, growth per frame from scale[0] to scale[1], timer, colour step |
| 2026-12-10 | `0015B8D8` | `func_0015B8D8` - -> `Particle_InitScatter` 2 | kind 27 init: start height, delayed timer, launch velocity from speed, pitch and yaw, colour step |
| 2026-12-10 | `0015CB00` | `func_0015CB00` - -> `Particle_InitBounce` 2 | kind 33 init: clears the bounce count, launch velocity from speed, pitch and yaw, optional quarter turn |
| 2026-12-10 | `0015CFA8` | `func_0015CFA8` - -> `Particle_InitArc` 2 | kind 34 init: velocity from speed and the sines and cosines of rot[0] and rot[1], timer |
| 2026-12-10 | `0015B7F8` | `func_0015B7F8` - -> `Particle_CircleCamera` 2 | kind 25 update: adds the turn change to the turn and the turn to the angle, wraps the angle to -PI..PI and places the particle at radius around the camera on that angle |
| 2026-12-10 | `0015BAE0` | `func_0015BAE0` - -> `Particle_UpdateChain` 2 | kind 28 update: on the last frame while segments_left > 0 it picks a turn, spawns kind 28 again one segment length further along pitch and yaw with segments_left - 1, sometimes twice; afterwards it fades the colour over the last 30 frames |
| 2026-12-10 | `0015AB40` | `func_0015AB40` - -> `Particle_UpdateJitterFall` 2 | kind 19 update: each frame puts the particle at a random point within radius of a centre on x and z, drops it by a growing fall speed, optionally rolls it at random, and ends it below the floor height or when a scale shrinks below zero |
| 2026-12-10 | `00146EF0` | `func_00146EF0` - -> `Swooper_Update` 2 | Installed as on_update by map_zone_b_init_b; keeps the actor at or above ground height, clears the swoop height and steps its animation. |
| 2026-12-10 | `00143358` | `func_00143358` - -> `Colossus_Init` 3 | Installs the colossus_* update, hit, wake and death handlers, clears the five bone effect handles bone_fx_release_all frees and queues colossus_idle_sleep. |
| 2026-12-10 | `00144E68` | `func_00144E68` - -> `SentinelBeacon_Init` 2 | Arms a sentinel beacon whose child is entity 0x19: installs the beacon update, alert and shrink handlers, defaults and shares its engage range with the child, queues sentinel_beacon_idle. |
| 2026-12-10 | `0014F550` | `func_0014F550` - -> `Flyer_GetAnimPhase` 2 | While the flyer channel-1 animation is its current one, maps bone 10 frame over the clip duration to -1..1 (mapobj_flyer_steer_to_goal steers with it); frame 20 triggers func_0012F9C0. |
| 2026-12-10 | `00149330` | `func_00149330` - -> `Beholder_StepWrappedAngle` 2 | Clamps *rate to +-limit degrees, adds it to *angle in radians and wraps the angle to -PI..PI; map_beholder_update_eye turns two eye bones with it. |
| 2026-12-10 | `00149700` | `func_00149700` - -> `Beholder_DriftTowardTarget` 2 | Moves the controller by a local velocity of +-aim_pos[2] per axis, signed by where its target lies in the actor frame, and steps the two eye turn rates the same way. |
| 2026-12-10 | `00144218` | `func_00144218` - -> `HoverGuard_Init` 2 | When its parent is entity 0x1A: clears its goal, places it at the parent anchor, installs the hover_entity_* handlers and queues map_w38_g_hover_guard_drop_step. |
| 2026-12-10 | `0014E2E8` | `func_0014E2E8` - -> `Flyer_Init` 3 | installs the flyer callbacks (mapobj_flyer_on_hit, mapobj_flyer_check_aggro, flyer on_update), sets the flyer goal to the anchor and queues map_w41_h_flyer_hover for entity 0x26, else map_w30_c_flyer_idle_setup |
| 2026-12-10 | `0014EC58` | `func_0014EC58` - -> `Flyer_Update` 3 | installed as on_update by Flyer_Init; per frame clamps the vertical velocity, eases the body to the flyer goal_pos, steps the anim channels and tilts the wings |
| 2026-12-10 | `001500C8` | `func_001500C8` - -> `Actor_PlayHitReaction` 2 | step 0 picks variant (action_param + 1 if the previous step was the on_hit_a/on_hit_b handler, else rand) mod 3 and frees the voice; later steps play anim_base + variant on every channel in part_mask, returning 1 once all finished; called by effect_sfx_and_step_motion |
| 2026-12-10 | `00144BF0` | `func_00144BF0` - -> `HoverEntity_TurnToward` 2 | sits among the hover_entity_* functions; adds entity_actor_yaw_turn_step toward target_pos to the work turn_rate, clamps it to +-max_rate and damps it by 0.9 on overshoot or once the facing is within max_rate of the target yaw |
| 2026-12-10 | `0014D930` | `func_0014D930` - -> `WingedFlyer_Init` 2 | clears the map_w31_i pitch/yaw/move speeds, hides the wing bones 2-5 from animation, installs map_w31_i_update_flyer and the map_w30_c flyer hit/death handlers, defaults height_limit/clip_dist, queues map_w31_b_nop_init and sets the map_w31_i pitch/yaw/move callbacks |
| 2026-12-10 | `0014B528` | `func_0014B528` - -> `Guardian_TurnToTarget` 3 | fifth band handler of the guardian (map_ops5.c table); turns at once when the target is within 10 degrees, else plays turn anim 0xF and lerps the yaw toward the target over 30 frames, then map_guardian_check_transitions or back to map_guardian_action_idle |
| 2026-12-10 | `00143480` | `func_00143480` - -> `Colossus_TurnToTarget` 3 | fifth band handler set by colossus_walk_alert; turns at once when the target is within 10 degrees, else plays anim 0xD and lerps the yaw toward the target over 40 frames, then back to colossus_walk_alert (same shape as Guardian_TurnToTarget) |
| 2026-12-10 | `00144DE0` | `func_00144DE0` - -> `HoverEntity_UpdateTrailFx` 2 | hover_entity_update calls it every frame while active; spawns effect 0x70 at the actor once, keeps the handle that hover_entity_release_trail_fx releases, and moves the effect to the actor |
| 2026-12-10 | `0014E258` | `func_0014E258` - -> `WingedFlyer_UpdateFx` 2 | map_w31_i_update_flyer (the on_update WingedFlyer_Init installs) calls it every frame; spawns effect 0x6C at the actor once, keeps the handle that map_w30_c_clear_effect releases, and moves the effect's particle to the actor |
| 2026-12-10 | `0014A238` | `func_0014A238` - -> `Lurker_Strafe` 2 | second band handler of map_lurker_action_step; turns toward the target and moves the lurker sideways (side from entity_w36_h_anchor_side_sign inside its area, else func_0012CE88) while anim 0xB plays, then re-picks the band handler |
| 2026-12-10 | `00145D08` | `func_00145D08` - -> `GuardianLeaper_Update` 2 | on_update installed by map_w46_g_guardian_init; aims the head bones while active, steps anim channels 2 and 1, wraps bone 2 pitch to -PI..PI while map_w30_f_attack_step runs and clears track_target each frame |
| 2026-12-10 | `00149EE8` | `func_00149EE8` - -> `Lurker_TurnToTarget` 2 | fourth band handler of map_lurker_action_step; keeps turning toward the target at 10 degrees a frame while it is within 10 degrees, else plays turn anim 0xE and lerps the yaw toward the target over 20 frames; leaves for map_lurker_action_attack / func_0014A500 when the band changes |
| 2026-12-10 | `0014A500` | `func_0014A500` - -> `Lurker_AimSpit` 2 | third band handler of map_lurker_action_step (also the strafe band of Lurker_TurnToTarget); faces the target (50 degrees a frame within 5 degrees, else turn anim 0xE and a 20-frame yaw lerp) and queues map_w49_d_lurker_spit after 120 frames |
| 2026-12-10 | `00142A68` | `func_00142A68` - -> `SentryScout_StrafeFire` 2 | first two band handlers of the sentry scout (map_w31_j_sentry_action, sentry_scout_*); drifts sideways against the target's facing (vel_x, clamped) and backward, fires shot 0x8B, after a burst of 3-4 shots sets sentry_scout_set_cooldown, and after 60 frames re-picks the band |
| 2026-12-10 | `0014F7F8` | `func_0014F7F8` - -> `Drake_BreathAttack` 2 | queued by mapobj_drake_idle; plays anim 2, raises the aim, allocates voice 4 at bone 8, emits breath through mapobj_drake_emit_breath until step_timer reaches 128, then returns to mapobj_drake_idle |
| 2026-12-10 | `001469B8` | `func_001469B8` - -> `Swooper_Lunge` 2 | queued by map_zone_b_action_swoop_b and map_w31_c_recover_push and a band handler of map_zone_b_action_idle_b; adds forward xz velocity bursts on animation 8 and hands over to map_zone_b_action_attack_b once in place |
| 2026-12-10 | `00145FE8` | `func_00145FE8` - -> `Leaper_HopAside` 2 | called by the map_w30_f patrol step after map_zone_b_set_jump_params; strafes, launches sideways with upward velocity after the take-off animation, spawns jump effects, returns 1 when the landing animation ends |
| 2026-12-10 | `001459A8` | `func_001459A8` - -> `GuardianLeaper_SpinJump` 2 | entered from guardian_entity_enter_a; turns 27 degrees off the target, plays animation 9 and jumps, spins with accelerating yaw while entity_try_apply hits, lands, decays the spin, plays animation 14 and returns to map_w30_f_attack_step |
| 2026-12-10 | `00147100` | `func_00147100` - -> `Ambusher_OrbitTarget` 2 | band step of map_w39_g_idle_step for entity 0x1F (others go to map_w31_c_state_ambush); orbits the target with enemy_set_orbit_dir and map_w46_a_strafe_orbit_step, reacts to the player strafe buttons, then flips orbit or hands over to enemy_leap_pursue / map_w46_f_leap_approach |
| 2026-12-10 | `0012F9C0` | `func_0012F9C0` - -> `Actor_PlaySfx` 3 | plays the actor sound sfx_ids[16 + index] with its packed parameter pair sfx_params[index] at the actor position through sound_ops_a_play_se_3d with the fixed range 2500, as Actor_PlaySfxRange does with a caller-given range |
| 2026-12-10 | `00132938` | `func_00132938` - -> `Actor_ResyncPeers` 2 | switches every other active actor slot with the same entity_id whose step handler is not entity_act_e_init_health to the entity_act_e_sync_entity_id step, then returns 1; the debug enter callbacks call it before changing mode |
| 2026-12-10 | `001775B0` | `func_001775B0` - -> `IconImage_Upload` 2 | uploads entry icon_id (0x7F means 0) of the icon image table as a 32x32 8-bit texture with its 16x16 palette and waits for each transfer; the quick-item icon drawer calls it with its icon id |
| 2026-12-10 | `0019B9B0` | `func_0019B9B0` - -> `RingBind_Init` 2 | spell init table entry: on a free slot with a target within 2048 it snaps to the target centre, marks it (0x120) and starts state 0, else ends in state 3; ring_act_bind_update, the next function, runs its states, as ring_act_seal_init precedes ring_act_seal_update |
| 2026-12-10 | `001665C0` | `func_001665C0` - -> `Texture_UploadStagePage` 2 | uploads 256x256 8-bit page number page of the stage asset buffer (0x10000 bytes each after 0x800) to VRAM 0x2640 and its 16x16 palette (0x400 bytes each at the start) to 0x3C40, waiting for each transfer |
| 2026-12-10 | `00169E80` | `func_00169E80` - -> `UiBorder_DrawVLine` 2 | draws texture 0x16 as a 3-unit wide vertical strip from (pos_x, pos_y) down by height through func_00178700 in screen coordinates (0x6C0/0x790 origin), the vertical twin of sound_w49_i_draw_hline before it |
| 2026-12-10 | `001378D8` | `func_001378D8` - -> `Stalker_KeepDistance` 2 | turns toward the target, damps the move speed when it points the wrong way, accelerates away (to -3) inside target_dist and toward (to 4) outside it, and moves forward; the stalker steps call it with their range thresholds and 210 |
| 2026-12-10 | `001318D8` | `func_001318D8` - -> `Actor_AttachChild` 2 | appends child to the end of the parent child/sibling chain unless it is already there (as a node or a node child); entity_w49_c_init_controllers links each controller to its parent with it |
| 2026-12-10 | `00136D88` | `func_00136D88` - -> `ModelCombat_TriggerArenaEffects` 2 | while channel 0 plays animation 1 it calls model_combat_arena_push for bone 21 at its frame 10 and for bone 18 at its frame 40 (bone effect inside the arena, sound either way); model_combat_pause calls it each frame |
| 2026-12-10 | `00134790` | `func_00134790` - -> `Player_DebugMove` 2 | debug-pad free move: steps the actor 50 units forward/back/sideways/up/down and turns it by one degree per button, saves its position to anchor_pos and restores it on a button press; player_enter_debug_move starts it |
| 2026-12-10 | `00137028` | `func_00137028` - -> `ModelCombat_DodgeJump` 2 | records the start position, takes the velocity and gravity of the given CombatDodge, plays its jump animation while moving and falling until the ground step lands (arena effect), then its landing animation and returns 1 when done; model_combat_dodge_back/right/left call it with their records |
| 2026-12-10 | `0015D288` | `func_0015D288` - -> `Particle_InitScalePulse` 2 | Init callback of particle kind 37 (kind init table): sets base = scale[1], amplitude = half of scale[0] - scale[1], the pair Particle_UpdateScalePulse swings the scale with |
| 2026-12-10 | `0015D2E0` | `func_0015D2E0` - -> `Particle_UpdateScalePulse` 3 | Sets scale[0..2] to base + amplitude * sin(2 pi * (frame counter mod period) / period) |
| 2026-12-10 | `00161898` | `func_00161898` - -> `Particle_InitToss` 2 | Init callback of particle kind 55: sets pitch_idx/yaw_idx from rot[0..1] and the launch velocity speed * direction that Particle_UpdateToss moves it by |
| 2026-12-10 | `00161968` | `func_00161968` - -> `Particle_UpdateToss` 2 | Update callback of kind 55: moves by the velocity, adds gravity (thousandths of 0.294) to it, shrinks the scale to zero, fades the colour in until fade_start and out after |
| 2026-12-10 | `00161BC0` | `func_00161BC0` - -> `Particle_InitOrientedToss` 2 | Init callback of particle kind 56: launch velocity as Particle_InitToss, then a quarter turn on rot[0] unless flags bit 8 and rot[0] negated; the kind 56 update falls like Particle_UpdateToss and turns the particle along its velocity (effect_fx_orient_from_vel) |
| 2026-12-10 | `00161680` | `func_00161680` - -> `Particle_UpdateGlowRise` 2 | Update callback of particle kind 54 (init effect_fx_glow_b_init): jitters x around center_x, grows scale[0] by scale[1], raises the glow by an accumulating rise, keeps rot[0..1] as its far corner and fades the colour in until fade_start and out after unless flags bit 0 |
| 2026-12-10 | `00160F28` | `func_00160F28` - -> `Particle_InitMoveInOut` 2 | Init callback of particle kind 51: speed per frame over duration, velocity along rot[0], the start moved out by duration frames of it, timer = 2 * duration + hold |
| 2026-12-10 | `00161010` | `func_00161010` - -> `Particle_UpdateMoveInOut` 2 | Update callback of particle kind 51: moves back by the velocity while more than duration + hold frames are left and out again once fewer than duration are left |
| 2026-12-10 | `001604C8` | `func_001604C8` - -> `Particle_InitBolt` 2 | Init callback of particle kind 50: keeps the starting pitch, negates rot[0], counts the segment, wraps the follow-up kind row to 0..2 and sets the timer to duration + 30 (the update spawns the next segment at timer - 30) |
| 2026-12-10 | `00160AE8` | `func_00160AE8` - -> `Particle_SteerBoltToTarget` 2 | Called by the kind 50 update: turns rot toward the target by up to PI (func_00162A40), adds a random jitter that grows with the distance, and returns 1 (clearing the spawn bits of mode) once the target is within 50 * scale[2] or max_segments is passed |
| 2026-12-10 | `00160CE0` | `func_00160CE0` - -> `Particle_PickBoltBranchTarget` 2 | Called by the kind 50 update before a branch segment: puts the spawn target in effect_particle_extra at 0.75 of the distance to the target, at a random yaw and a pitch redrawn until it lies between -135 and -45 degrees |
| 2026-12-10 | `0015DB38` | `func_0015DB38` - -> `Particle_UpdateSpiralRise` 2 | Update callback of particle kind 42 (init mapobj_act_b_spiral_rise_init_b): turns around a centre or the camera at a radius that grows, rises, fades the colour over the timer and steps the scale (in thousandths) before or after scale_delay |
| 2026-12-10 | `0015D480` | `func_0015D480` - -> `Particle_UpdateDriftFade` 2 | Update callback of particle kind 39 (init mapobj_act_b_drift_fade_init): fades the colour over the timer, raises alpha by 4 up to the start alpha the init kept, slows the velocity by 0.99, pushes it by D_0034C310 and a rise of 0.016, moves and grows |
| 2026-12-10 | `00160348` | `func_00160348` - -> `Particle_UpdateBeamDrift` 1 | Update callback of particle kind 49 (init effect_emit_c_beam_init): the same body as Particle_UpdateDriftFade in a unit of its own |
| 2026-12-10 | `0015CE60` | `func_0015CE60` - -> `Particle_StepColorFade` 2 | Called by the kind 33 update: adds colour_step clamped at 255 while timer > fade_start; at fade_start sets colour_step = colour / fade_start (and clears flags bit 0x10 unless the model render flag bit 0 is set); afterwards subtracts it clamped at 0 |
| 2026-12-10 | `0015D038` | `func_0015D038` - -> `Particle_UpdateArc` 2 | Update callback of particle kind 34 (init Particle_InitArc): adds gravity 0.294 to the velocity, moves by it and runs the colour fade of Particle_StepColorFade inline |
| 2026-12-10 | `0015EA90` | `func_0015EA90` - -> `Particle_InitGlide` 2 | Init callback of particle kind 46: growth per frame from scale[0] to scale[1] over the duration, colour step over duration - fade_start, yaw_idx from the heading |
| 2026-12-10 | `0015EB70` | `func_0015EB70` - -> `Particle_UpdateGlide` 2 | Update callback of particle kind 46: moves along yaw_idx at a speed that changes by accel, grows on the axes axis_flags leaves free and runs the colour fade unless flags bit 0 |
| 2026-12-10 | `001611B0` | `func_001611B0` - -> `Particle_InitCenteredGlow` 2 | kind 53 init (D_00330738[53]); sets the quad corners around the centre it keeps in scale[2..3] and the colour step to the target over life - fade_start, as effect_fx_glow_b_init |
| 2026-12-10 | `00161328` | `func_00161328` - -> `Particle_UpdateCenteredGlow` 2 | kind 53 update (D_00330830[53]); rises the centre, re-places the quad corners around it and fades the colour as Particle_UpdateGlowRise |
| 2026-12-10 | `0015F2B0` | `func_0015F2B0` - -> `Particle_LiftVortex` 2 | vortex state 2 (D_00330928[2], kind 47): spins up round the centre D_00354DD0 while the radius shrinks by 0.92 a frame and the vortex rises to -140, then sets state 3 |
| 2026-12-10 | `0015F000` | `func_0015F000` - -> `Particle_RaiseVortex` 2 | vortex state 0 (D_00330928[0], kind 47): flies in along the spawn angles while rising, slows above -250 and aims at the centre D_00354DD0 before setting state 1 |
| 2026-12-10 | `0015ED58` | `func_0015ED58` - -> `Particle_InitVortex` 2 | kind 47 init (D_00330738[47]); the update mapobj_act_a_update_vortex runs the vortex states D_00330928 from duration 0, which it sets |
| 2026-12-10 | `0015E728` | `func_0015E728` - -> `Particle_UpdateSink` 2 | kinds 44/45 update (D_00330830[44], [45]); moves along yaw_idx, calls mapobj_act_a_update_height (pos[1] = base_y - sink * scale[1]), spins, grows and fades |
| 2026-12-10 | `0015A2A8` | `func_0015A2A8` - -> `Particle_UpdateSwell` 2 | kind 15 update (D_00330830[15]); grows scale[1] below 64 by an accelerating step, rolls rot[2] with the wrap, and fades the colour |
| 2026-12-10 | `0015A4F0` | `func_0015A4F0` - -> `Particle_UpdateGrowRoll` 2 | kind 16 update (D_00330830[16]); grows scale per axis_flags, snaps behind the player on bit 4, rolls rot[2] with the wrap and fades the colour |
| 2026-12-10 | `00161FC8` | `func_00161FC8` - -> `Particle_InitFlyDrop` 2 | Init callback of a particle kind in the kind init table (D_00330738): sets the launch velocity from speed, pitch and yaw, and a timer of flight + hold + fall; the update (func_00162108) flies, hangs, then drops it to the floor. |
| 2026-12-10 | `001621A8` | `func_001621A8` - -> `Particle_InitArcBolt` 2 | Init callback paired in the kind tables with effect_fx_arc_update: keeps the spawn pitch for the bolt the update emits and turns rot[0] around. |
| 2026-12-10 | `00161EA8` | `func_00161EA8` - -> `Particle_FadeColorInOut` 2 | Raises colour by color_step toward 255 while the timer is above fade_start, then sets color_step to colour / fade_start and lowers colour toward 0; called by the toss kind update. |
| 2026-12-10 | `00162108` | `func_00162108` - -> `Particle_UpdateFlyDrop` 2 | Update callback of the Particle_InitFlyDrop kind (D_00330830): flies while the timer is above duration + fade_start, hangs, then slows the velocity to a third and falls via Particle_FlyDropFall. |
| 2026-12-10 | `001634A0` | `func_001634A0` - -> `Particle_FlyDropMove` 2 | Moves the particle by minus its velocity; the fly phase of Particle_UpdateFlyDrop. |
| 2026-12-10 | `001634D8` | `func_001634D8` - -> `Particle_FlyDropFall` 2 | Moves by the velocity, adds gravity to vel[1], damps the spin, bounces at floor_y (halves vel x/z, -1/4 vel y) and fades the colour to 0; the fall phase of Particle_UpdateFlyDrop. |
| 2026-12-10 | `001624A0` | `func_001624A0` - -> `Particle_SteerArcBolt` 2 | Twin of mapobj_act_a_steer_toward: turns the arc bolt angles toward the target via func_00162A40 with a jitter scaled by distance over speed, returns 1 within 50 x scale[2] or past max_steps; effect_fx_arc_update calls it before spawning the next segment. |
| 2026-12-10 | `00162BF8` | `func_00162BF8` - -> `Effect_AimAngles` 3 | Writes the pitch atan2f(-(dy), sqrtf(dx*dx + dz*dz)) and the yaw atan2f(-dx, -dz) of the direction from one point to another. |
| 2026-12-10 | `00162A40` | `func_00162A40` - -> `Effect_TurnToward` 3 | Takes the pitch and yaw toward target from Effect_AimAngles and turns rot[0] and rot[1] toward them by at most max_angle per call, wrapping each into -PI..PI. |
| 2026-12-10 | `00162E28` | `func_00162E28` - -> `Particle_ScatterBurst` 2 | End step of the scatter kind when its mode is set (enemy_w39_a_step_scatter): spawns four kind 0x12/0x21 particles along its pitch and yaw, shrinking with distance, then sets the timer to 1. |
| 2026-12-10 | `00163158` | `func_00163158` - -> `Particle_ScatterFall` 2 | End step of the scatter kind when its mode is clear: moves by the velocity under gravity, bounces at start_y and fades the colour in toward 255 then out after fade_start. |
| 2026-12-10 | `00164120` | `func_00164120` - -> `Sound_ApplyBgmVolume` 2 | sets bgm_driver_state volume from the BGM volume option (x4 - 1) less 4 per fade step, min 1, and sends it to the playing sequence |
| 2026-12-10 | `00165218` | `func_00165218` - -> `Sound_PlaySeAtPoint` 2 | fills se_voice_scratch_ptr as a 3D sound effect (state 1) at a given point and range with no position pointer, program 60 by default, then starts it |
| 2026-12-10 | `00165280` | `func_00165280` - -> `Sound_PlaySeLoopAtPoint` 2 | as Sound_PlaySeAtPoint with state 2 and the loop flag set, like sound_ops_a_play_se_3d_loop |
| 2026-12-10 | `00163790` | `func_00163790` - -> `Sound_LoadStageSeVoice` 2 | loads voice 5 from the stage header sound banks 0/1 into bgm_driver_state, sets the GameWork load-failed flag on error, resends and frees the samples |
| 2026-12-10 | `00163840` | `func_00163840` - -> `Sound_LoadStageBgm` 2 | loads the stage BGM voice (banks 2/3) and its one or four sequences into bgm_driver_state, mode 2 for four stage kinds |
| 2026-12-10 | `00163CA8` | `func_00163CA8` - -> `Sound_UpdateBgm` 2 | per frame: steps the BGM fade, and when the sequence ends picks the next slot (day/evening/night/morning by game_clock_state.hour in mode 1, alternating in mode 2) and plays it |
| 2026-12-10 | `001649F8` | `func_001649F8` - -> `Sound_UpdateSeVoices` 2 | per frame over se_voice_slots: ends one-shots after 10 frames, keeps 3D voices volume/pan/bend from func_001768F0 (note on, controls, note off), fades state-100 voices by 4 |
| 2026-12-10 | `00161CB8` | `func_00161CB8` - -> `Particle_UpdateFadingToss` 2 | the toss kind step (ParticleWorkToss): moves by vel, gravity on vel[1], shrinks the scale, orients to the velocity, then Particle_FadeColorInOut |
| 2026-12-10 | `00161E00` | `effect_fx_orient_from_vel` 0 -> `Particle_OrientToVelocity` 2 | sets rot from the toss velocity (yaw atan2 x/z, pitch atan2 -y/xz) plus a quarter turn unless flag 0x100 |
| 2026-12-10 | `00132278` | `func_00132278` - -> `ActorDebug_RunMenu` 2 | steps a cursor over the five-line actor_debug_menu table with the debug pad and starts the chosen line step handler on confirm |
| 2026-12-10 | `00136760` | `func_00136760` - -> `ModelCombat_CastAimedSpell` 2 | turns to the target, plays anim 10, spawns aimed spell 0x83 from bone 10 at frame 26, back to model_combat_idle when the anim ends |
| 2026-12-10 | `001381D0` | `func_001381D0` - -> `Sentinel_MeleeStrike` 2 | plays sfx 1 and anim 16, in close range plays sfx 0 and applies a hit while bone 3 is in frames 30-43, then back to model_behav_sentinel_idle |
| 2026-12-10 | `00134BB0` | `func_00134BB0` - -> `ActorCombat_SwingAttack` 2 | turns to the target for 20 frames, blends anim 11 on both channels, sfx 2 at frame 60, one hit in frames 50-70, then face target or re-pick by band; may break off to entity_w48_i_player_alert_blend |
| 2026-12-10 | `00133458` | `func_00133458` - -> `ActorCombat_LeapAttack` 2 | gives up if the target is 150 below, winds up with anim 9, entity_act_f_launch_jump + sfx 3, hits while airborne (frames 30-999) under gravity, lands with anim 13 and re-picks |
| 2026-12-10 | `001325E8` | `func_001325E8` - -> `ActorDebug_PlaceAtCamera` 2 | keeps the actor at a debug-pad adjustable offset (default 500 ahead) from the camera, rotated by the camera yaw, at eye height; returns to ActorDebug_RunMenu on confirm |
| 2026-12-10 | `00131D40` | `func_00131D40` - -> `Actor_Update` 2 | per-frame controller update: spell mark countdown, death (on_damage) and hit (on_hit_a/b) dispatch, step_timer++, runs actor_step_modes[step_mode], wraps the model rotation to -pi..pi and calls on_update |
| 2026-12-10 | `00137428` | `func_00137428` - -> `Stalker_Idle` 2 | stops, loops anim 0, turns to the target and picks the next step by distance band (Stalker_MeleeAttack, approach, wait, retreat); the step Stalker_Init queues |
| 2026-12-10 | `00130D68` | `func_00130D68` - -> `Actor_AimBoneAtTarget` 2 | copies the controller target position, raises it by height and turns bone_idx (relative to parent_idx) toward it with entity_aim_bone_euler at the given per-axis rates |
| 2026-12-10 | `0013A050` | `func_0013A050` - -> `ModelAct_FaceTarget` 2 | re-picks by band (attack/approach/patrol turn); otherwise plays the turn anim and, when the target is 10 degrees or more off, turns the yaw over 40 frames with anim 9 (entity_lerp_actor_yaw) |
| 2026-12-10 | `00134488` | `func_00134488` - -> `Player_AlertParentNearby` 2 | when the target, or failing that another living actor, is within 150 XZ and 1 unit of height, passes its position to player_alert_parent |
| 2026-12-10 | `0015A800` | `func_0015A800` - -> `Particle_InitGrowTumble` 2 | Init callback of particle kind 18 (init table D_00330738): grow per frame from scale[0] to scale[1] over the duration, pitch flipped, colour step over the fade span; its update spins all three angles |
| 2026-12-10 | `0015A8B8` | `func_0015A8B8` - -> `Particle_UpdateGrowTumble` 2 | Update callback of particle kind 18 (update table D_00330830): grows on the axes axis_flags leaves free, adds spin[0..2] to rot[0..2] with the angle wrap, colour fade |
| 2026-12-10 | `0015B070` | `func_0015B070` - -> `Particle_InitFlyGrowFlipPitch` 2 | Init callback of particle kind 21 (init table D_00330738): Particle_InitFlyGrow with sub_state 0 and rot[0] negated after pitch_idx is taken from it |
| 2026-12-10 | `00159C70` | `func_00159C70` - -> `Particle_UpdateFlyDir` 2 | Update callback of particle kind 12 (update table D_00330830): moves pos back along the direction its init (enemy_w34_i_matrix_fade_init) set, at a speed changed by accel each frame, or with flag 0x10 snaps behind the player and offsets by the distance flown; colour fade |
| 2026-12-10 | `001598A8` | `func_001598A8` - -> `Particle_UpdateArch` 2 | Update callback of particle kind 11 (update table D_00330830; init Particle_InitColorFade): rolls rot[1] with the angle wrap, widens scale x/z from 0 to width over the duration unless keep_width, sets scale y to height * sinf(timer * PI / duration), fades the colour |
| 2026-12-10 | `0015C818` | `func_0015C818` - -> `Particle_UpdateBounceFade` 2 | Update callback of particle kind 32 (update table D_00330830): moves by its velocity under gravity, shrinks, bounces at floor_y (halves vel x/z, -1/4 vel y) and restarts the fade on each bounce up to max_bounces, colour fade |
| 2026-12-10 | `0015CBF8` | `func_0015CBF8` - -> `Particle_UpdateBounce` 2 | Update callback of particle kind 33 (update table D_00330830; init Particle_InitBounce): falls by its velocity under gravity, shrinks, bounces at floor_y up to max_bounces, turns to face its velocity (enemy_act_a_orient_from_vel) and steps the colour fade |
| 2026-12-10 | `0015C700` | `func_0015C700` - -> `Particle_UpdateGrowRise` 2 | Update callback of particle kind 31 (update table D_00330830; init enemy_act_a_init_scale_pulse sets rise = rise_start and rise_decay = rise_start / (duration / 2)): grows scale x/z by grow and scale y by rise, then lowers rise by rise_decay |
| 2026-12-10 | `0015A148` | `func_0015A148` - -> `Particle_CycleModelParts` 2 | Update callback of particle kinds 14 and 17 (update table D_00330830; kind 14 init enemy_act_b_part_track_init): every interval frames finds the active model part (item_w44_c_find_active_part, state 1) and renumbers the part states so the next part becomes active; ends the particle when none is |
| 2026-12-10 | `001653E0` | `func_001653E0` - -> `Ui_InitImageTable` 2 | Points the 128 UI image header pointers at common archive entry 1 and the image data pointer past them; func_00166410 uploads image N and its CLUT from those offsets |
| 2026-12-10 | `00163A58` | `func_00163A58` - -> `Sound_FreeStageBanks` 2 | Frees the BGM sequences, the BGM and stage sound effect voice banks that Sound_LoadStageBgm and Sound_LoadStageSeVoice of the same unit load, and resets the BGM state |
| 2026-12-10 | `00164240` | `func_00164240` - -> `Sound_FreeStageBgm` 2 | Frees the BGM sequences and BGM voice bank and resets the BGM state; both callers then queue and load a new BGM pack |
| 2026-12-10 | `00164068` | `func_00164068` - -> `Sound_InitAudioNoReverb` 1 | Initialises the sound driver, sound effect slots and BGM state like Sound_InitAudioSystem but adds no reverb; no direct callers |
| 2026-12-10 | `00165420` | `func_00165420` - -> `RingMenu_Init` 2 | Sets ring_menu_work to the start state of the given mode, resets the menu cursor, sums the learned magic levels, clears the equip slots and the ring menu buffer it is given and points ring_menu_list_entries into it |
| 2026-12-10 | `00166900` | `func_00166900` - -> `UiPanel_DrawBackground` 1 | Draws UI image 3 stretched over the given rectangle with the given grey level; called by the menu screens before their contents |
| 2026-12-10 | `00165580` | `func_00165580` - -> `RingMenu_Update` 2 | Calls the ring_menu_state_handlers entry for ring_menu_work.state each frame, draws the menu prompts and counts frames while the result is not negative, returns ring_menu_work.result |
| 2026-12-10 | `0016B5E8` | `func_0016B5E8` - -> `ListMenu_Open` 2 | Sets the list menu state to 1 with the given selection, resets every entry to the start position and sends the cursor to the selected entry; effect_emit_a_close_menu beside it sets the state back to 0 |
| 2026-12-10 | `001680F0` | `func_001680F0` - -> `MenuCursor_Draw` 2 | Steps item_cursor_interp into menu_cursor_x/y while it runs, draws the eight-by-eight frame animation of UI image 7 at the cursor and records the drawn position |
| 2026-12-10 | `00157718` | `func_00157718` - -> `WindZone_Init` 2 | Sets wind_zone_think as the update callback and queues wind_zone_setup as the first step of a wind zone controller. |
| 2026-12-10 | `001578D8` | `func_001578D8` - -> `WindZone_CalcPush` 3 | Scales the zone facing by strength times the linear falloff over depth and half width of the camera position in the zone; 0 when the camera is outside. |
| 2026-12-10 | `001577C0` | `func_001577C0` - -> `WindZone_PushCamera` 2 | Step of a wind zone: adds the push from WindZone_CalcPush to game_camera.pos x/z, damps the drift; the debug button queues wind_zone_setup again. |
| 2026-12-10 | `00154DD8` | `func_00154DD8` - -> `Strafe_HopAroundTarget` 2 | Step of an enemy that hops sideways around its target on animation frames 19/47, damps its velocity between hops and on frames 9/34 counts the hops down and picks lunge, watch or walk-home steps. |
| 2026-12-10 | `001551E8` | `func_001551E8` - -> `HomeReturn_WatchTarget` 2 | Step that turns to keep facing the target and after home_return_watch_time frames (or when the linked handler is the walk home) queues the walk back home. |
| 2026-12-10 | `001554F8` | `func_001554F8` - -> `HomeReturn_WalkHome` 3 | Step that turns toward anchor_pos, walks there until within 300 units, turns half a circle and queues enemy_act_c_init. |
| 2026-12-10 | `00152B88` | `func_00152B88` - -> `Orb_FireVolley` 2 | Orb step: after a random wait spawns spell 0xAA at a random distance around the orb, turning the aim each shot, for a random number of shots, then effect_orb_choose_mode. |
| 2026-12-10 | `00152D58` | `func_00152D58` - -> `Orb_ChargeTarget` 2 | Orb step: after a random hover sets its velocity toward the target, steers at it and applies its hit (entity_try_apply mode 2) once while fast enough; heading away ends the charge. |
| 2026-12-10 | `00151330` | `func_00151330` - -> `Guardian_StepAndAimHead` 2 | turns to the target, side-steps and steps forward/back by target band (entity_actor_move_strafe), holds height over the anchor, eases body yaw, and when asked clamps the head pitch toward the target; called by the zone C guardian attack steps |
| 2026-12-10 | `00169020` | `func_00169020` - -> `StatusPanel_DrawStats` 3 | Draws the player name, ~LEVEL, H P, M P, EXP and NEXT labels with the values of game_work_state (level, cur/max hp and mp, exp, next_exp) in the status panel frame |
| 2026-12-10 | `00169D28` | `sound_w49_i_draw_hline` 0 -> `UiBorder_DrawHLine` 2 | Horizontal twin of UiBorder_DrawVLine: a strip of UI image 6 one pixel tall and width wide at (x, y); StatusPanel_DrawStats draws its separator lines with it |
| 2026-12-10 | `00168CD8` | `item_act_b_draw_element_badge` 0 -> `StatusPanel_DrawStatBadge` 2 | Draws the 16x8 badge image 11 + stat index (indices 1 and 3 swapped) at (x, y); func_001694A0 calls it for the seven stat rows of the status panel |
| 2026-12-10 | `00169480` | `item_act_b_get_stat_color` 0 -> `StatusPanel_PickStatColor` 2 | Returns text colour 0, 1 or 2 for a positive, zero or negative value; func_001694A0 colours each stat value with it |
| 2026-12-10 | `00165B48` | `func_00165B48` - -> `RingMenu_BuildCategoryList` 2 | Fills ring_menu_list_entries with the owned rings whose RingDef.unk_06 equals the given category, the count reduced by the copies in game_work_state.equipped_rings when asked; same list layout as ring_build_owned_list |
| 2026-12-10 | `00166260` | `func_00166260` - -> `RingMenu_FormatEquippedLabels` 3 | fills the labels of list menus 2 and 3 with the names of the ten equipped rings (game_work_state.equipped_rings, spell_entry_table names), empty when the slot is free |
| 2026-12-10 | `0016AE58` | `func_0016AE58` - -> `UiOption_DrawChoice` 2 | draws the upper or lower half of UI image 0x34 (two stacked option words); func_00173A20 calls it in pairs at x 0x198/0x1F8 per option row, alpha 0x80 for the half matching the game_work_state option byte and 0x30 for the other |
| 2026-12-10 | `0013EB28` | `func_0013EB28` - -> `HoverFlyer_Init` 1 | AI kind 16 init (kind init table): sets the wing-flap update, fall and push-recover callbacks and queues the hover step that holds the flyer near its target height |
| 2026-12-10 | `00140A20` | `func_00140A20` - -> `BossPart_KillParent` 2 | on_damage callback of a boss part (collision_w46_c init): marks the parent dying, queues the parent on_damage step and deactivates the part |
| 2026-12-10 | `001407F0` | `func_001407F0` - -> `BossPart_SyncSpellMarks` 2 | for the paired entity ids 0x13/0x20 (boss and its part, callers pass parent or child) copies the higher spell_mark and spell_rank to the other controller |
| 2026-12-10 | `0013F4C0` | `func_0013F4C0` - -> `PartBoss_Init` 1 | AI kind 19 init (kind init table): marks bones 17-24 as not animated, sets a part flag and installs the multi-part boss callbacks (collision_act_b_boss_*) before queueing the boss idle step |
| 2026-12-10 | `001416B8` | `func_001416B8` - -> `OrbStalker_Init` 2 | AI kind 21 init (kind init table): clears the orb handle, spawns the orb (map_w31_j_stalker_update_orb) and installs the player_stalker callbacks and idle step |
| 2026-12-10 | `0013DBC0` | `func_0013DBC0` - -> `PatrolFlyer_Init` 1 | AI kind 15 init (kind init table): wing-flap flyer callbacks, home yaw from the actor, default clip and engage ranges, deactivates when the parent is dead, else queues its hover step around the anchor |
| 2026-12-10 | `001417E8` | `func_001417E8` - -> `OrbStalker_Alert` 1 | OrbStalker step: plays sound 3 and animation 15 once, then hands over to the chase step func_001418B8 or the idle step by target band |
| 2026-12-10 | `00140C18` | `func_00140C18` - -> `PerchFlyer_TakeOff` 2 | band step after player_flyer_perch_wait: sets a goal height 200 below, backs off, eases pitch and turns the yaw half a circle over 30 frames, then hands over to player_flyer_dispatch |
| 2026-12-10 | `0013CF78` | `func_0013CF78` - -> `PatrolBoss_Advance` 1 | mode-0 sub-step of collision_w29_d_update: plays channel animation b and moves forward (sound at frame 46) until the animation ends, then switches to the tracked sub mode |
| 2026-12-10 | `0013CE28` | `func_0013CE28` - -> `PatrolBoss_Die` 2 | on_damage step of the collision_w47_i boss: waits for its active flag to clear, plays the death animation and sound, deactivates 60 frames after the animation ends |
| 2026-12-10 | `0013DF90` | `func_0013DF90` - -> `PatrolFlyer_Engage` 1 | PatrolFlyer step queued by its hover step when it engages: strafes around the target (PatrolFlyer_PickStrafeSpeed), queues collision_w47_h_flyer_attack when close in height, returns to the hover step after a random 120-240 frames in range |
| 2026-12-10 | `0013E2F0` | `func_0013E2F0` - -> `PatrolFlyer_PickStrafeSpeed` 2 | returns the given speed signed toward the side of the target; within 15 degrees of it the sign follows the nearest peer velocity or the own velocity instead |
| 2026-12-10 | `0013DCF0` | `func_0013DCF0` - -> `PatrolFlyer_Hover` 2 | PatrolFlyer step: drifts randomly around its anchor (effect_set_origin at the start), keeping off the nearest peer; when collision_w36_b_should_engage_target fires it waits 1-120 frames and queues PatrolFlyer_Engage |
| 2026-12-10 | `00141EE8` | `func_00141EE8` - -> `OrbStalker_TurnToTarget` 2 | turns the orb stalker toward its target: picks turn anim 12/13/14 from entity_ctrl_yaw_diff_to_target (beyond 100 deg), then hands back to the spit attack/idle step band |
| 2026-12-10 | `0013D838` | `func_0013D838` - -> `PartSpin_Step` 2 | ramps ctrl velocity z to a cap over 18 frames, then decays it until the channel anim ends, advancing the spin angle each frame; returns 1 when the spin is done (collision_w47_i_part_idle waits on it) |
| 2026-12-10 | `0013D9D0` | `func_0013D9D0` - -> `PartSpin_PlaceOnCircle` 2 | wraps the spin phase by its period, places the actor on a circle of the work radius around anchor_pos with cosf/sinf, sets its yaw and the yaw of stage prop 46 |
| 2026-12-10 | `0013AFC8` | `func_0013AFC8` - -> `Flyer_DiveDrop` 2 | plays dive anim 0xE then 0xF, drops the flyer 124 units with a falling speed that grows each frame while it moves forward at a capped speed, then queues the flyer hover step func_0013A490 |
| 2026-12-10 | `001411E8` | `func_001411E8` - -> `PerchFlyer_EvadeSpell` 2 | on_alert of the perch flyer (set in collision_w46_c_flyer_init): while perched or chasing, if a spell passes within 200 across, 100 up/down and 800 ahead (and the target is over 400 away), drops the flyer and banks it away from the spell |
| 2026-12-10 | `001414A0` | `func_001414A0` - -> `PerchFlyer_Update` 2 | on_update of the perch flyer (collision_w46_c_flyer_init): advances the flap anim, on each wingbeat sets the flap rate and lifts or drops it toward its goal height, eases bank angle back to 0, and turns back when flying away from its anchor |
| 2026-12-10 | `0013FCF8` | `func_0013FCF8` - -> `PartBoss_Die` 2 | on_damage step of the part boss (PartBoss_Init): flags the child, lifts the head bone 23 by a decaying speed while easing its rotation to zero, then eases the tail pitch to zero and deactivates itself and its child |
| 2026-12-10 | `00142118` | `func_00142118` - -> `Stalker_ChaseTarget` 2 | the stalker chase step (map_w31_j_stalker_get_chase_fn returns it): loops anim 8, steers its yaw speed toward the target after 0x79 frames, pulses forward speed on anim frames 1 and 12, and leaps (map_w48_b_stalker_leap_attack) when within 30 deg and 300 units |
| 2026-12-10 | `0013AA28` | `func_0013AA28` - -> `Flyer_Descend` 2 | winged flyer step queued by func_0013A490: plays anims 9-0xA, sinks with a downward speed of at least 1.2 until it reaches its ground height (work 0x54), then sets handlers a and hovers (anim 0xB, collision_w41_f_flyer_hover_step); states 6/7 are pad-driven debug hooks |
| 2026-12-10 | `0013A490` | `func_0013A490` - -> `Flyer_Circle` 2 | winged flyer hover step: aims at a point 500 units out from the target, turns toward it at a capped turn rate (or eases the rate down inside the anchor range), banks, moves via model_act_a_flyer_move, and after 0x3D frames in band 3 facing the target within 45 deg queues Flyer_Descend |
| 2026-12-10 | `0013BD90` | `func_0013BD90` - -> `Guard_ShieldTurn` 1 | guard step queued by script_behav_guard_*: raises the shield (anim 9, sfx 3 at frame 0x11, attacks if the target is still close), turns toward a point ahead of the moving target (lerp when over 15 deg), lowers the shield, then sets the patrol speed scale from how far the target moved and returns to script_behav_guard_patrol |
| 2026-12-10 | `00140250` | `func_00140250` - -> `PartBoss_SolveNeckChain` 2 | two-pass IK on the part boss neck bones 17-23: pulls each joint toward the head target keeping its bone length, then re-aims each bone at the next joint with collision_act_c_clamp_bone_euler, wraps the angles and rebuilds the bone matrices |
| 2026-12-10 | `0012CC68` | `func_0012CC68` - -> `Actor_CalcBoneTargetAngles` 3 | Transforms a world point into a bone frame (entity_w31_a_world_to_bone_local) and writes its pitch and yaw (atan2f), returning the yaw. |
| 2026-12-10 | `0012CB70` | `func_0012CB70` - -> `Actor_WorldToLocalPos` 3 | Subtracts the actor position from a world point and rotates the difference into the actor frame (transposed view matrix). |
| 2026-12-10 | `0012B540` | `func_0012B540` - -> `Actor_PlayAnim` 3 | Checks the id against the bank clip count, sets the channel loop/active bits and channel anim, and restarts every bone of the channel at keyframe 0 (entity_act_c_try_play_anim plays through it). |
| 2026-12-10 | `0012B0D0` | `func_0012B0D0` - -> `Actor_ResetAnimPose` 3 | Puts every bone back on the first key of animation 0 (position, rotation, scale copied, channel 1, frame 0) and clears the eight channel anims to 0xFF. |
| 2026-12-10 | `0012CE88` | `func_0012CE88` - -> `Actor_CalcStrafeSign` 2 | Returns +1/-1: toward the anchor when the actor is out of its bounds, else from the sign of the target yaw difference; callers scale strafe speeds by it (entity_actor_move_strafe in map_w44_a2.c). |
| 2026-12-10 | `0012F1D8` | `func_0012F1D8` - -> `DebugTune_EditS16` 3 | Debug value editor: once per frame, select toggles it, debug up/down move a cursor over the entries (skipping NULL values) and left/right step the chosen value in its range with entity_w46_h_step_s16_range. |
| 2026-12-10 | `0012F2F0` | `func_0012F2F0` - -> `DebugTune_EditS32` 3 | Debug value editor: once per frame, select toggles it, debug up/down move a cursor over the entries (skipping NULL values) and left/right step the chosen value in its range with debug_adjust_s32. |
| 2026-12-10 | `0012F418` | `func_0012F418` - -> `DebugTune_EditF32` 3 | Debug value editor: once per frame, select toggles it, debug up/down move a cursor over the entries (skipping NULL values) and left/right step the chosen value in its range with debug_adjust_f32. |
| 2026-12-10 | `0012D600` | `func_0012D600` - -> `Aim_ClampDirection` 3 | Takes the pitch and yaw of a direction (atan2f), clamps them to the given limits and, if either was clamped, rebuilds the direction from the clamped angles with its old length; returns whether it clamped (AimLimits callers). |
| 2026-12-10 | `0012F160` | `func_0012F160` - -> `Bone_EaseRotTowardMatrix` 2 | Converts a matrix to three angles (entity_get_target_vec -> func_0012EEB0) and eases each of the given angles toward them (entity_act_h_ease_angle_toward); func_0012DDA0/func_0012DF90 pass bones[i].rot. |
| 2026-12-10 | `0012DDA0` | `func_0012DDA0` - -> `Bone_AimAtPoint` 2 | Builds an aim basis from the bone (in its parent frame) toward a world point, clamped by AimLimits, and eases the bone rotation toward it (Bone_EaseRotTowardMatrix); entity_aim_bone_clamped_deg wraps it with limits in degrees. |
| 2026-12-10 | `0012DF90` | `func_0012DF90` - -> `Bone_AimAtPointDeg` 2 | As Bone_AimAtPoint with the limits given in degrees and a pitch offset in degrees applied to the basis (entity_act_h_rot_matrix_x) before easing. |
| 2026-12-10 | `0012EEB0` | `func_0012EEB0` - -> `Matrix_ToEulerYZX` 2 | Copies a matrix without its translation, takes the Y angle from the rotated X axis (atan2f), the Z angle from its height, undoes both (sceVu0RotMatrixY/Z) and takes the X angle from the Z axis; all three wrapped to -PI..PI. |
| 2026-12-10 | `0012EBB0` | `func_0012EBB0` - -> `Matrix_ToEulerZYX` 2 | As Matrix_ToEulerYZX with the Z angle taken first (atan2f of the X axis in the XY plane) and the Y angle second; when the X axis points backwards the angles are flipped by PI. |
| 2026-12-10 | `0012A8C8` | `func_0012A8C8` - -> `Inventory_AddItem` 2 | script op passes item id and count; adds count to the item, ring, ring-stock or magic table by id range and clamps 0..99 |
| 2026-12-10 | `0012A658` | `func_0012A658` - -> `ItemDrop_Update` 2 | Called every frame from main: moves the falling item drops (item_drops, spawned by func_0012A450 when an enemy dies) and bounces them on the floor, then shows or hides the stage item models from their taken bits. |
| 2026-12-10 | `0012B240` | `func_0012B240` - -> `Actor_AdvanceAnim` 3 | Advances the frame timer of every bone in the channel mask by frame_step, eases the bone toward the Hermite-interpolated keyframe pose by blend, and loops or holds a clip that ran out. |
| 2026-12-10 | `0012D138` | `func_0012D138` - -> `Actor_CalcTargetBand` 3 | Returns 4 when the target is beyond ActorTargetRange.max_y in height or max_angle in yaw, else the first of the four distance thresholds the XZ distance is within (4 if none); entity_ctrl_get_target_band returns it. |
| 2026-12-10 | `00129F78` | `func_00129F78` - -> `Light_SetBrightnessMode` 2 | Sets the colour matrix diagonal to 1, 0.5, 0.48 or 0.35 and the GS clear colour by a mode switch. |
| 2026-12-10 | `0015DE00` | `func_0015DE00` - -> `Particle_UpdateArcBolt` 2 | Kind 43 entry of the particle update table D_00330830; on the ParticleWorkArcBolt spawn frame it spawns the next bolt segment from the row table and possibly one branch |
| 2026-12-10 | `00160518` | `func_00160518` - -> `Particle_UpdateBolt` 2 | Kind 50 entry of the particle update table D_00330830 (Particle_InitBolt is its init); fades the palette colour in its last 30 frames and on the ParticleWorkBolt spawn frame spawns the next segment and possibly one branch |
| 2026-12-10 | `00157B60` | `func_00157B60` - -> `EnemyDebugMenu_RunMainPage` 2 | enemy_debug_menu_init opens it as the first page and the other pages return to it on button 0x4000; moves the cursor over the nine lines of enemy_debug_menu_pages and opens the selected page on button 0x2000 |
| 2026-12-10 | `00158AD8` | `func_00158AD8` - -> `Particle_Spawn` 3 | takes the first free slot of the 0x200-particle pool, zeroes it, sets kind/model/pos/rot/scale/colour, copies effect_particle_params and calls the kind init callback; returns the particle or NULL |
| 2026-12-10 | `00156178` | `func_00156178` - -> `Wyvern_FlyToGoalAndLand` 1 | step handler: turns toward the target or swims to the goal at 0x30/0x34/0x54, plays the land animation (anim 9) with a landing hit, folds the wings (anim 8), then queues enemy_w41_e_wyvern_combo_step |
| 2026-12-10 | `00193020` | `func_00193020` - -> `TrackSpell_FindNearestSpell` 2 | returns the nearest active, enabled spell of the given team (smallest func_0017D408 value) other than itself; player_spell_track_update stores it as its target spell |
| 2026-12-10 | `001934E0` | `func_001934E0` - -> `OrbSpell_FindNearestSpell` 2 | returns the nearest active, enabled spell of the given team (smallest func_0017D408 value) other than itself; player_spell_orb_init/update store it as the target spell |
| 2026-12-10 | `00193B68` | `func_00193B68` - -> `StormSpell_Charge` 2 | state 0 of the storm spell (D_0034C218[0], dispatched by player_spell_storm_update): grows the ring wave over 0xB4 frames, starts the looping sound, then switches to state 1 |
| 2026-12-10 | `00193F68` | `func_00193F68` - -> `StormSpell_FadeOut` 2 | state 2 of the storm spell (D_0034C218[2]): stops the looping sound at frame 40, shrinks the ring effect and fades the camera flash |
| 2026-12-10 | `001941C8` | `func_001941C8` - -> `BarrierSpell_Init` 3 | init of spell kind 0x45: prints "barrier redo!!" when it replaces a running copy, sets the player aura timer to 600 frames |
| 2026-12-10 | `001942C8` | `func_001942C8` - -> `BarrierSpell_Update` 2 | update of spell kind 0x45 (D_0034BD68), whose init is BarrierSpell_Init: keeps the spell at the camera and draws the aura particle, faded in and out over the aura timer |
| 2026-12-10 | `00191E10` | `func_00191E10` - -> `CureSpell_Update` 2 | update of spell kind 0x3D (D_0034BD68) whose init is map_zone_a_cure_init: spawns its two bursts at frames 110 and 80, plays its sounds, runs the flash and clears game_work_state.unk_272[0] (a status gate) at frame 60 |
| 2026-12-10 | `001922C0` | `func_001922C0` - -> `CureSpell_Flash` 2 | called by CureSpell_Update below frame 80: a camera flash of colour (0, 24, 16) that rises over 16 frames and falls over 64 |
| 2026-12-10 | `00191F10` | `func_00191F10` - -> `CureSpell_SpawnGlow` 1 | called once by CureSpell_Update at frame 110: spawns one screen sprite (particle kind 0x69/0x35, GS TEX0 in the spawn parameters) at the screen centre in palette colour 4 |
| 2026-12-10 | `00192088` | `func_00192088` - -> `CureSpell_SpawnRings` 1 | called once by CureSpell_Update at frame 80: spawns three screen sprites (kind 0x2A/0x35) at the screen centre, growing to scale 4, 8 and 10, in palette colour 3 |
| 2026-12-10 | `00192438` | `func_00192438` - -> `HealSpell_Update` 2 | update of spell kind 0x3E (init map_zone_a_heal_init_b): camera flash rising then falling, and at frame 60 player_add_hp with the element power of the spell (func_001BBC00) times 3.2 |
| 2026-12-10 | `00192AB0` | `func_00192AB0` - -> `ScreenFlashSpell_Update` 2 | update of spell kind 0x3F (init player_w31_e_screen_flash_init): camera flash faded over player_render_work.aura_timer_b, a sprite every 32 frames (ScreenFlashSpell_SpawnSprite), ends with the timer |
| 2026-12-10 | `00192BB0` | `func_00192BB0` - -> `ScreenFlashSpell_SpawnSprite` 1 | called every 32 frames by ScreenFlashSpell_Update: spawns one screen sprite (kind 0x69/0x35) at the screen centre in palette colour 4 |
| 2026-12-10 | `001959D8` | `func_001959D8` - -> `PillarSpell_Swirl` 2 | state 1 of the pillar spell (D_0034C250[1], dispatched by map_spell_pillar_update): pillar burst at its start, swirl particles widening over 65 frames, sound at frame 60, then state 2 |
| 2026-12-10 | `00195AD8` | `func_00195AD8` - -> `PillarSpell_Burst` 2 | state 2 of the pillar spell (D_0034C250[2]): func_001A2BE0 pairs every 4 frames, func_001A2820 and two sounds at frame 4, then state 3 |
| 2026-12-10 | `00193658` | `func_00193658` - -> `BurstSpell_Update` 2 | update of spell kind 0x42 (D_0034BD68[0x42]): camera flash in palette colour 5 rising over frames 16-32 and falling over 0-16, plus a kind 0x22 particle scaled by the same alpha |
| 2026-12-10 | `00193828` | `func_00193828` - -> `BurstSpell_SpawnSprites` 1 | called once by player_spell_burst_init (init of spell kind 0x42): spawns 16 screen sprites (kind 0x69/0x35, GS TEX0 in the spawn parameters) at random screen positions, random scale 0.25-2, in palette colour 5 |
| 2026-12-10 | `00191AF8` | `func_00191AF8` - -> `HealOrbSpell_Sparkle` 1 | state 2 of spell kind 0x3A (D_0034C208[2], dispatched by map_zone_a_orb_update): plays sound 0x207 when func_0017C738 reports a hit, and every 4 frames spawns a kind 0x0C particle near the spell in a random palette colour (D_0034BFB0) |
| 2026-12-10 | `001925D8` | `func_001925D8` - -> `HealSpell_SpawnSprites` 1 | called once by map_zone_a_heal_init_b (init of spell kind 0x3E): spawns 8 then 32 screen sprites (kinds 0x69 and 0x59, GS TEX0 in the spawn parameters) at random points on screen, in palette colour 4 |
| 2026-12-10 | `00194520` | `func_00194520` - -> `TargetSpell_SpawnBolts` 1 | state 0 of spell kind 0x46 (D_0034C228[0]): snaps to the target (timer 1 when lost), aura rising over 90 frames and fading after 330, and every 10 frames from 91 to 330 spawns a kind 0x47 spell at a random point 1500-2250 units round it |
| 2026-12-10 | `00194B38` | `func_00194B38` - -> `TargetBoltSpell_Fly` 1 | state 1 of spell kind 0x47 (D_0034C230[1]), the bolts TargetSpell_SpawnBolts spawns: runs effect_spell_state_funcs[0] and func_0017C738; on a hit (1, 0x200) two hit effects and sound 5, on 0x100 func_001A12C0 and timer 1, else a trail particle (kind 0x74) or the scatter spark at its last frame |
| 2026-12-10 | `00194F58` | `func_00194F58` - -> `SkySpell_Fall` 2 | state 1 of the sky spell (D_0034C238[1]): moves with effect_spell_state_funcs[0], trail particle and column (func_001A2528); when below the ground point it spawns ripple and shockwave rings, plays 0x20D, keeps its target in struck_target and goes to state 2 for 90 frames |
| 2026-12-10 | `00195138` | `func_00195138` - -> `SkySpell_Strike` 2 | state 2 of the sky spell (D_0034C238[2]): beam hits between its position and 550 below at frames 60 and 30, column shrinking with the timer; at frame 1 stops its loop sound and goes to state 3 |
| 2026-12-10 | `00195798` | `func_00195798` - -> `PillarSpell_Rise` 2 | state 0 of the pillar spell (D_0034C250[0]): sound at 180, func_001A3490 and aura pulses while the timer runs down from 180, then func_001A3608, hides and syncs the target and goes to state 1 |
| 2026-12-10 | `00195BE0` | `func_00195BE0` - -> `PillarSpell_Strike` 2 | state 3 of the pillar spell (D_0034C250[3]): syncs the target above 64, camera flash and aura pulses fading, hit check (func_0017C738) with sound 0x1F5 at frame 64 |
| 2026-12-10 | `001960A8` | `func_001960A8` - -> `DropSpell_Lift` 2 | state 1 of the drop spell (D_0034C268[1]): loop sound from 316 to 16, lifts the target on a sine curve (map_spell_drop_offset_target) with a glow, camera flash under 32, func_001A3A40/func_001A37C0 under 16, hit check at 16, then state 2 |
| 2026-12-10 | `00194D38` | `func_00194D38` - -> `SkySpell_Init` 2 | init of spell kind 0x48 (D_0034BB30[0x48]): gives up (state 4, 64 frames) with no target within 2048 or no ground point, else keeps the target, pitches down, keeps its start height in origin_y, 60 frames of state 0 and marks the target (0x118) |
| 2026-12-10 | `00195318` | `func_00195318` - -> `SkySpell_Dissipate` 2 | state 3 of the sky spell (D_0034C238[3]): the column fades with timer/92 while every 4 frames two ring particles (kinds 0x2A, 0x29) rise from 600 below to the spell |
| 2026-12-10 | `001984E8` | `func_001984E8` - -> `MissileSpell_Init` 1 | Init of the spell kind whose update is ring_spell_missile_update: offsets the spell 96 ahead of its caster and binds it to its target, then its states fly it at the target (func_00198618). |
| 2026-12-10 | `00198580` | `func_00198580` - -> `MissileSpell_Launch` 1 | State 0 of the spell kind whose update is ring_spell_missile_update (state table D_0034C2A0): at timer 10 spawns spell 0xE at the spell, then plays a sound and enters the flight state. |
| 2026-12-10 | `00198618` | `func_00198618` - -> `MissileSpell_Fly` 1 | State 1 of the same kind: moves the spell with the shared flight handler, tests it for hits (func_0017C738) and on a hit plays two sounds and ends; otherwise draws its trail. |
| 2026-12-10 | `00199660` | `func_00199660` - -> `BoltSpell_Init` 1 | Init of the kind whose update is ring_cast_k_update_bolt (init table D_0034BB30): binds the target and starts the spell 32 units back along its direction. |
| 2026-12-10 | `001973F8` | `func_001973F8` - -> `HealWaveSpell_Update` 2 | Update of the spell kind initialised by player_w38_b_heal_init (tables D_0034BB30/D_0034BD68): flashes the screen and at timer 60 adds HP computed by func_001BBC00 from the player's stats and the spell's element power. |
| 2026-12-10 | `00197590` | `func_00197590` - -> `HealWaveSpell_SpawnSprites` 1 | Called by player_w38_b_heal_init: spawns 32 screen sprites (particle kind 0x35) in random places along the bottom of the screen in palette colour 4. |
| 2026-12-10 | `00197028` | `func_00197028` - -> `SnareSpell_Strike` 1 | State 2 of the kind whose states are ring_spell_snare_charge/lock (state table D_0034C290): at timer 180 and 105 spawns the strike effects with sounds, flashes the screen and at 105 tests the spell for hits (func_0017C738). |
| 2026-12-10 | `00196690` | `func_00196690` - -> `VortexSpell_Grow` 1 | State 1 of the kind updated by map_spell_vortex_update (state table D_0034C278): in its last 20 frames draws the ring (func_001A4A68) and grows its second size by 2.5 a frame. |
| 2026-12-10 | `00196818` | `func_00196818` - -> `VortexSpell_Strike` 1 | State 2 of the same kind: draws the ring, at timer 145 spawns rings with a sound and tests the spell for hits (func_0017C738), then flashes the screen. |
| 2026-12-10 | `00199E40` | `func_00199E40` - -> `TargetSnareSpell_Grow` 1 | State 0 of the kind updated by ring_cast_k_update_snare (state table D_0034C2C8): scales its effects up over 120 frames, then hides and releases the target. |
| 2026-12-10 | `00199FC8` | `func_00199FC8` - -> `TargetSnareSpell_Strike` 1 | State 1 of the same kind: at timer 70 spawns the strike effects, tests the spell for hits (func_0017C738) and flashes the screen. |
| 2026-12-10 | `00198C98` | `func_00198C98` - -> `BeamSpell_Fade` 1 | State 2 of the kind whose states are player_w48_h_beam_charge_update and ring_spell_beam_sustain (state table D_0034C2B0): the beam glow fades with the timer over 60 frames, with a screen flash, and at timer 60 the spell releases its marks. |
| 2026-12-10 | `00197F40` | `func_00197F40` - -> `CureWaveSpell_SpawnSprites` 1 | spawns kind-0x35 screen sprites at random screen points; called only by the cure wave update while its timer is 0x59-0x68 |
| 2026-12-10 | `00197B28` | `func_00197B28` - -> `CureWaveSpell_SpawnCastSprites` 1 | screen sprite bursts (kind 0x35, two loops of 8 and 32) spawned once by ring_spell_cure_init when the cure spell is cast |
| 2026-12-10 | `0019A408` | `func_0019A408` - -> `WaveSpell_Init` 1 | init entry of spell kind 0x56 in the init table D_0034BB30; its state table D_0034C2D8 runs the wave states (spin emitters func_001A8888) |
| 2026-12-10 | `0019ACD8` | `func_0019ACD8` - -> `WaveSpell_Strike` 1 | state 3 of the wave spell (state table D_0034C2D8): at timer 0x3C it adds the target health as hit damage and bursts particles, at 0x2D a second burst |
| 2026-12-10 | `001969F8` | `func_001969F8` - -> `VortexSpell_Shrink` 1 | state 2 of the vortex spell (state table D_0034C278): its ring sizes shrink each frame (unk_3C -= 32, unk_40 *= 0.95) while the orb fades |
| 2026-12-10 | `00198F08` | `func_00198F08` - -> `BoltStormSpell_Update` 2 | update of spell kind 0x53 (update table D_0034BD68): charges until timer 0x40, then spawns 32 spells 0x54 (the bolt, BoltSpell_Init) with SPELL_DEF(0x2D) and plays 0x1FB three times |
| 2026-12-10 | `0019C1C8` | `func_0019C1C8` - -> `Spell_CalcPulseScale` 3 | Scale grows over the first 30 frames, then pulses by a 32-frame sine (same body as ui_menu_effect_calc_pulse_scale). |
| 2026-12-10 | `0019C2A0` | `func_0019C2A0` - -> `Spell_FallAndSpawnImpact` 2 | Moves through menu_spell_move_gravity and spawns spell 0x10 (the impact ui_w36_j_spell_spawn_impact spawns) when it lands or its hit test passes. |
| 2026-12-10 | `0019C610` | `func_0019C610` - -> `Spell_EmitSparkle` 2 | Every 8th frame spawns one particle at a random offset of up to 32 around the spell in palette colour 7. |
| 2026-12-10 | `0019C7F8` | `func_0019C7F8` - -> `Spell_WanderToTarget` 2 | Turns toward the target point in its work area with a random wander that grows with the distance; ends on arrival, timeout or a hit (spawning the impact spell 0x10). |
| 2026-12-10 | `0019C3A0` | `func_0019C3A0` - -> `Spell_CenterOnOwnerBones` 2 | Places the spell midway between two bones (0x1A, 0x1D) of its owner and sparks between them while they are closer than 30; ends when the owner is gone. |
| 2026-12-10 | `0019BEC8` | `func_0019BEC8` - -> `RingSeal_Strike` 1 | State 0 of the seal ring (D_0034C300[0]): runs its effect over the timer, then sets state 1, spawns the seal effect and runs the hit test (scale 0.75), with a sound on a hit. |
| 2026-12-10 | `0019BFA0` | `func_0019BFA0` - -> `RingSeal_Restrike` 1 | State 1 of the seal ring (D_0034C300[1]): runs its effect over the timer, then sets state 2 (hold), clears the hit record and runs the hit test again (scale 0.25), with a sound on a hit. |
| 2026-12-10 | `0019BB08` | `func_0019BB08` - -> `RingBind_Strike` 2 | State 1 of the bind ring (D_0034C2F0[1]): hit tests at frames 0x38, 0x62, 0x94 (scale 0.2) and 0xC (0.4) with a sound on each hit, then state 2 (hold). |
| 2026-12-10 | `0019CF58` | `func_0019CF58` - -> `Spell_EmitBeam` 2 | Spawns the beam particle (kinds 0xB/0x2B) from pos to target_pos in palette colour 4 unless they are closer than 50 (the body of player_w40_d_emit_beam_hit with other sizes). |
| 2026-12-10 | `0019CCA8` | `func_0019CCA8` - -> `Spell_OrbitPointPair` 3 | Turns two angles in the spell work area each frame and writes the two opposite points at radius on the sphere they give round the spell. |
| 2026-12-10 | `0019D7A8` | `func_0019D7A8` - -> `Spell_BankWithTurn` 3 | Sets rot[2] to 0.9 of itself plus twice the wrapped yaw change since the last frame, and keeps the yaw for the next. |
| 2026-12-10 | `0019F898` | `func_0019F898` - -> `TrackSpell_CheckTargetHit` 2 | Called by player_spell_track_update: 1 while the spell is outside frames 0x3D-0x2CF or its target spell is gone or unreachable, 2 when the two hit radii touch, else 0 (the body of player_w40_c_check_target_hit). |
| 2026-12-10 | `001A0330` | `func_001A0330` - -> `Spell_EmitWaveRing` 2 | spawns a ground ring particle (kind 0x7E) at spell->pos whose radius grows with elapsed/180 and spins with the frame counter |
| 2026-12-10 | `001A12C0` | `func_001A12C0` - -> `Spell_EmitFloorSpin` 2 | spawns one particle (kind 0x74) at spell->pos with the floor height below it, tilting spell->rot[0] by -1 and spinning rot[1] by PI each call |
| 2026-12-10 | `001A1490` | `func_001A1490` - -> `Spell_EmitFloorSpray` 2 | spawns 12 particles (kind 0x59) 50 units behind spell->pos along a randomly jittered heading, with the floor height below the spell |
| 2026-12-10 | `001A0E68` | `func_001A0E68` - -> `Spell_EmitStarBurst` 1 | spawns 8 particles (kind 0x25) fanned round the roll axis at 45-degree steps, then one flash particle (kind 0x9E); TargetBoltSpell_Fly runs it on a hit |
| 2026-12-10 | `001A1B90` | `func_001A1B90` - -> `Spell_EmitGroundRing` 2 | spawns 16 particles (kind 0xC) whose yaw steps round the circle, at the floor height of the given point; SkySpell_Fall runs it at its ground point |
| 2026-12-10 | `001A21B8` | `func_001A21B8` - -> `Spell_EmitGroundSpray` 2 | spawns 32 particles (kind 0x57) 16 units off the given point at random headings and upward pitches; SkySpell_Fall runs it at its ground point |
| 2026-12-10 | `001A1880` | `func_001A1880` - -> `Spell_EmitGroundDust` 2 | spawns 2 particles (kind 0x58) at random points up to 128 round and 150 below the given point, then one particle (kind 0x89) at the point itself; SkySpell_Fall runs it at the spell position |
| 2026-12-10 | `001A0960` | `func_001A0960` - -> `Spell_EmitFloorSplash` 2 | spawns 16 particles (kind 0x57) 16 units off the given point at random headings and upward pitches, clipped at the floor below the point (the floorless Spell_EmitGroundSpray spawns 32) |
| 2026-12-10 | `0019FD10` | `func_0019FD10` - -> `OrbSpell_SpawnRing` 2 | update step of the orb spell (player_spell_orb_update): four particles (kinds 0x80-0x83) on a turning ring of the work radius round the spell, faded in over 60 frames and out after 0x2D0, each with a glow and a trail link (func_00193300) while it has a target |
| 2026-12-10 | `0019EBC0` | `func_0019EBC0` - -> `Spell_EmitGyroRings` 2 | three ring particles (kind 0x17) at the spell on crossed axes (base, +90 degrees pitch, +90 degrees yaw) turning with the frame counter, each pulsing by its own sine and faded in over the first 60 frames |
| 2026-12-10 | `0019D090` | `func_0019D090` - -> `Spell_EmitScaledBeam` 2 | Spell_EmitBeam with the beam width scaled by a radius argument (radius * 0.15 / 5 across, radius / 16 deep), palette colour 4 at double strength; ring_act_spawn_random_arc draws its arcs with it |
| 2026-12-10 | `001A04D8` | `func_001A04D8` - -> `Spell_EmitWaveSpark` 2 | spawns one particle (kind 0x21) at a random heading on a circle round the spell whose radius grows with elapsed/180 (up to 350), life 30 + elapsed/6; StormSpell_Charge runs it with Spell_EmitWaveRing |
| 2026-12-10 | `001A2528` | `func_001A2528` - -> `SkySpell_SpawnColumn` 1 | Called by the sky spell states; spawns one upright particle (kind 0x88) 600 below the given point, its height grown with the timer. |
| 2026-12-10 | `001A3A40` | `func_001A3A40` - -> `DropSpell_SpawnShards` 1 | Called by DropSpell_Lift; spawns three particles (kind 0x58) at the spell, each turned by a random angle from the spell rotation reversed. |
| 2026-12-10 | `001A4BC8` | `func_001A4BC8` - -> `VortexSpell_SpawnSpark` 1 | Called by the vortex states; spawns one particle (kind 0x25) at a random point within 350 of the spell. |
| 2026-12-10 | `001A7418` | `func_001A7418` - -> `TargetSnareSpell_SpawnSpinRing` 1 | Called by TargetSnareSpell_Grow/Strike; spawns one particle (kind 0x8B) under the spell, turning with the frame counter, scaled by its arguments. |
| 2026-12-10 | `001A7D78` | `func_001A7D78` - -> `TargetSnareSpell_SpawnRings` 1 | Called by TargetSnareSpell_Strike; spawns four flat particles (kinds 0x94, 0x23) at the spell in palette colours 4 and 5. |
| 2026-12-10 | `001A8668` | `func_001A8668` - -> `TargetSnareSpell_SpawnSpark` 1 | Called by TargetSnareSpell_Strike; spawns one particle (kind 0x25) at a random point within 350 of the spell, 768 below it (as VortexSpell_SpawnSpark). |
| 2026-12-10 | `00191950` | `func_00191950` - -> `HealOrbSpell_Charge` 2 | State 0 of the heal orb spell (D_0034C208 before HealOrbSpell_Sparkle): spawns the cast effect 0xE at timer 10 and enters state 1 with timer 0x8D. |
| 2026-12-10 | `001919E8` | `func_001919E8` - -> `HealOrbSpell_Fly` 2 | State 1 of the heal orb spell: runs the move state, and on a func_0017C738 hit plays SE 0x200/0x201 and enters the sparkle state 2. |
| 2026-12-10 | `001914A8` | `func_001914A8` - -> `MinorHealSpell_Update` 2 | Update of spell kind 0x3A (D_0034BD68): camera flash while the timer runs down, adds func_001BBC00(stats, elem_power) * 16 / 10 HP at 0x30 (HealSpell_Update adds * 32 / 10). |
| 2026-12-10 | `00191640` | `func_00191640` - -> `MinorHealSpell_SpawnSprites` 2 | Called by the kind 0x3A init (map_zone_a_heal_init_a): spawns 16 screen sprites (kind 0x35) at random points, as HealSpell_SpawnSprites does for the larger heal. |
| 2026-12-10 | `0018EE70` | `func_0018EE70` - -> `GroundTrailSpell_Charge` 2 | State 0 of spell kind 0x35 (D_0034C1D0): spawns the cast effect 0xE at timer 10, then starts the loop SE 0x218 and enters state 1, which runs the ground move step. |
| 2026-12-10 | `0018E200` | `func_0018E200` - -> `TrapSpell_Charge` 1 | State 0 of spell kind 0x34 (D_0034C1C0): spawns the cast effect 0xE at timer 10, then plays SE 0x1F4 and enters state 1, which waits up to 0x4B0 frames for a hit or the ground. |
| 2026-12-10 | `0018F200` | `func_0018F200` - -> `LatchSpell_Charge` 1 | State 0 of spell kind 0x36 (D_0034C1D8): spawns the cast effect 0xE at timer 10, then plays SE 0x1FB and enters state 1 (fly); state 2 follows the struck target (effect_w33_c_follow_target_center). |
| 2026-12-10 | `00190238` | `func_00190238` - -> `WhirlSpell_Charge` 1 | State 0 of spell kind 0x38 (D_0034C1E8): spawns the cast effect 0xE at timer 10, then plays SE 0x1FB and enters state 1 (fly); state 2 spins the spell where it struck. |
| 2026-12-10 | `00190720` | `func_00190720` - -> `GroundRushSpell_Charge` 1 | State 0 of spell kind 0x39 (D_0034C1F8): spawns the cast effect 0xE at timer 10, then starts the loop SE 0x1F7 and enters state 1, which runs the ground move step. |
| 2026-12-10 | `001902C8` | `func_001902C8` - -> `WhirlSpell_Fly` 1 | State 1 of spell kind 0x38 (D_0034C1E8): runs the move step and spawns its trail; on a func_0017C738 hit plays SE 0x1F5 and enters state 2. |
| 2026-12-10 | `0018C780` | `func_0018C780` - -> `SparkEmitter_Update` 2 | Update of spell kind 0x2A (init effect_w31_h_spark_emitter_init copies the spawn parameters into the spell): every interval frames spawns one particle of kind 0x27 with a random tilt and spin. |
| 2026-12-10 | `0018D300` | `func_0018D300` - -> `LightningSpell_Aim` 1 | State 0 of spell kind 0x2F (D_0034C1B8): takes the nearest target (func_0017C500), places the strike point, spawns the bolt particle (kind 0x32) and enters state 1 when the target is within 1024. |
| 2026-12-10 | `0018F6D0` | `func_0018F6D0` - -> `LatchSpell_Cling` 1 | State 2 of spell kind 0x36 (D_0034C1D8): eases onto the struck target centre, then follows it (effect_w33_c_follow_target_center) spawning two spinning particles each frame. |
| 2026-12-10 | `0018D500` | `func_0018D500` - -> `LightningSpell_Strike` 2 | kind 0x2F state 1 (D_0034C1B8[1]); plays the strike se, spawns the bolt cross, the flash and 32 sparks |
| 2026-12-10 | `001907B8` | `func_001907B8` - -> `GroundRushSpell_Run` 2 | kind 0x39 state 1 (D_0034C1F8[1]): moves along the ground (move_ground), on a hit sets state 2, spawns the rushing dust and sparks |
| 2026-12-10 | `001904F8` | `func_001904F8` - -> `WhirlSpell_TurnBack` 1 | kind 0x38 state 2 (D_0034C1E8[2]): turns the spell round (yaw + PI, pitch negated) and spawns particle kind 0x5E at the floor |
| 2026-12-10 | `001A8888` | `func_001A8888` - -> `WaveSpell_OrbitPointPair` 2 | Same body as Spell_OrbitPointPair on the wave spell work (turns spin_a/spin_b, places two opposite points round the spell); called only by the wave spell states func_0019A4C0 and func_0019A7E8. |
| 2026-12-10 | `001A8B38` | `func_001A8B38` - -> `WaveSpell_EmitBeam` 2 | Spell_EmitBeam with spell palette 9: a beam particle (0xB/0x2B) from one point to another when they are 50 or more apart; called by the wave spell state func_0019A4C0. |
| 2026-12-10 | `001A8C70` | `func_001A8C70` - -> `Spell_EmitBoltBeam` 2 | Spell_EmitScaledBeam with palette 5: a beam particle scaled by a radius between two points 50 or more apart; called by ring_cast_a_spawn_random_bolt for its random bolts. |
| 2026-12-10 | `001AB480` | `func_001AB480` - -> `SeekSpell_Init` 2 | Init table entry of the seek spell (its update and states are ring_cast_i_spell_a_update/_seek): offsets and binds the spell, 600-frame timer, random pitch and yaw. |
| 2026-12-10 | `001AB6C8` | `func_001AB6C8` - -> `SeekSpell_Chase` 2 | Seek spell state 1 (after ring_cast_i_spell_a_seek): runs the move step, then func_001B8AF0: lost target goes back to seeking with the saved timer, a reach starts state 2 with sound 0x1F5. |
| 2026-12-10 | `001ABB20` | `func_001ABB20` - -> `FactionSpell_Init` 1 | Init table entry whose states are func_001ABBB8 (launch), func_001ABC48 (flight, blocked by target data flag 0x40) and func_001ABE20 (hit effect that calls effect_w29_b_set_spell_faction at frame 0x78): offsets and binds the spell, timer 10. |
| 2026-12-10 | `001ABBB8` | `func_001ABBB8` - -> `FactionSpell_Launch` 1 | State 0 of the faction spell: spawns cast effect 0xE at timer 10, then plays sound 0x1F4 and starts the flight state with a 201-frame timer (as MissileSpell_Launch). |
| 2026-12-10 | `001AC158` | `func_001AC158` - -> `FactionPillarSpell_Init` 1 | Init table entry whose states are func_001AC1F0 (launch), func_001AC280 (flight, blocked by target data flag 0x20) and func_001AC4C8 (pillar of particles on the target, effect_w29_b_set_spell_faction at frame 0x78): offsets and binds the spell, timer 10. |
| 2026-12-10 | `001AC1F0` | `func_001AC1F0` - -> `FactionPillarSpell_Launch` 1 | State 0 of the faction pillar spell: spawns cast effect 0xE at timer 10, then plays sound 0x1F4 and starts the flight state with a 201-frame timer (as MissileSpell_Launch). |
| 2026-12-10 | `001AC9D0` | `func_001AC9D0` - -> `BoundSpell_Launch` 1 | State 0 of the spell that ring_w49_j_init_bound_spell inits (state table D_0034C750): spawns cast effect 0xE at timer 10, then the 141-frame flight state with sound 0x1FB (as MissileSpell_Launch). |
| 2026-12-10 | `001AD980` | `func_001AD980` - -> `LastingSpell_Launch` 1 | State 0 of the spell that ring_cast_g_spell_a_init inits (state table D_0034C760; its hit state lasts 901 frames): spawns cast effect 0xE at timer 10, then sound 0x1FB and the 181-frame flight state. |
| 2026-12-10 | `001ABC48` | `func_001ABC48` - -> `FactionSpell_Fly` 2 | State 1 of the faction spell (state table D_0034C730): runs the move step and func_0017C738; flying it leaves a trail particle (0x1C) turning with the frame counter, on a hit unless the target data has flag 0x40 it plays sound 0x205 and starts state 2 for 121 frames, otherwise it ends. |
| 2026-12-10 | `001ABE20` | `func_001ABE20` - -> `FactionSpell_RingTarget` 1 | State 2 of the faction spell: follows the target centre, draws a column of ring particles (0x17) over the target height that builds up and fades out over 120 frames, and calls effect_w29_b_set_spell_faction at frame 120. |
| 2026-12-10 | `001AC280` | `func_001AC280` - -> `FactionPillarSpell_Fly` 2 | State 1 of the faction pillar spell (state table D_0034C740): as FactionSpell_Fly with two extra spark particles (0x22) and target data flag 0x20 blocking the hit. |
| 2026-12-10 | `001AC4C8` | `func_001AC4C8` - -> `FactionPillarSpell_RingTarget` 1 | State 2 of the faction pillar spell: FactionSpell_RingTarget with the second probe and sine helpers, plus one tall particle (0x56) at the target each frame. |
| 2026-12-10 | `001ADA10` | `func_001ADA10` - -> `LastingSpell_Fly` 2 | State 1 of the lasting spell (state table D_0034C760): runs the move step, trail particles 0x5E and every 8 frames 0x5F; on a hit unless the target data has flag 0x80 or the spell already has a sibling it plays sound 0x1F5 and starts state 2 for 901 frames, otherwise state 4. |
| 2026-12-10 | `001AB760` | `func_001AB760` - -> `SeekSpell_DestroyTarget` 2 | State 2 of the seek spell (after SeekSpell_Chase reaches its target spell): clears the target spell, stops its sound slot, and bursts 24 sparks (0x22) and 4 flashes (kind 1) at the spell. |
| 2026-12-10 | `001AB1C8` | `func_001AB1C8` - -> `RingSeal_EmitSideGlows` 1 | Called by ring_act_seal_hold with the timer: spawns two particles (kind 0x76) 32 above the spell, turned 90 degrees either side of its yaw, faded in over the first 60 frames. |
| 2026-12-10 | `001A9248` | `func_001A9248` - -> `RingBind_EmitStarBurst` 2 | RingBind_Strike calls it at each hit (timers 0x38/0x62/0x94); body is the Spell_EmitStarBurst shape: 24 rays, 12 sparks, flash, se 0x216 |
| 2026-12-10 | `001A95C8` | `func_001A95C8` - -> `RingBind_EmitFinalStarBurst` 2 | RingBind_Strike calls it at timer 0xC before the power-4 hit; longer-lived star burst (life 0x14, 32 sparks) of the same shape |
| 2026-12-10 | `001AA548` | `func_001AA548` - -> `RingSeal_EmitStarBurst` 2 | RingSeal_Strike/Restrike call it when the seal lands; 40-ray star burst, 24 sparks, flash, se 0x216 |
| 2026-12-10 | `001AA8E0` | `func_001AA8E0` - -> `RingSeal_EmitStrikeGlows` 2 | RingSeal_Strike calls it each frame with the timer: the two side glows (kind 0x76) of RingSeal_EmitSideGlows spinning and moving out by timer*50, a 0x29 flash every 4th frame |
| 2026-12-10 | `001AAE40` | `func_001AAE40` - -> `RingSeal_EmitRestrikeGlows` 2 | RingSeal_Restrike calls it each frame with the timer: the two side glows (kind 0x76) at a distance that grows with the timer, holds at 384, then swings back on the sine table |
| 2026-12-10 | `001AA0F8` | `func_001AA0F8` - -> `RingBind_EmitSparks` 1 | RingBind_Strike calls it every frame of its last phase: kind-1 sparks thrown to a random point 32..128 out on a sphere while the timer is under 13, three 0x29 flashes at timer 12 |
| 2026-12-10 | `001A9948` | `func_001A9948` - -> `RingBind_EmitFlankingSparks` 1 | func_0019BA90 calls it every frame while the timer is 0x1F or more: a kind-1 spark and a kind-3 streak at 384 units to each side of the spell (yaw +/- HALF_PI) |
| 2026-12-10 | `001AD0E8` | `func_001AD0E8` - -> `BoundSpell_Hold` 1 | state 2 of the bound spell (D_0034C750), entered from the flight state on a hit with timer 0x3D: starts a looping se at timer 0x3C with 16 sparks, holds 60 frames with a glow, at timer 1 stops the loop, plays se 0x1F8 and throws 6 floor sparks |
| 2026-12-10 | `001A6140` | `func_001A6140` - -> `SnareSpell_SpawnLockBurst` 2 | ring_spell_snare_lock calls it once at timer 0x20 with the lock sounds; spawns 16 particles (kind 0x97) fanned round the point in front of the caster, each with a SnareSpell_SpawnLockSparks cluster |
| 2026-12-10 | `001A5F00` | `func_001A5F00` - -> `SnareSpell_SpawnLockSparks` 2 | called only by SnareSpell_SpawnLockBurst, once per burst particle: four small rising particles (kind 0xC) at the given point |
| 2026-12-10 | `001A2820` | `func_001A2820` - -> `PillarSpell_SpawnBurst` 1 | PillarSpell_Burst calls it once at timer 4 with the burst sounds; four expanding particles (kinds 0x8B, 0x1E) at the spell position and four random sparks (0x29) |
| 2026-12-10 | `00188020` | `func_00188020` - -> `SpinSpell_Charge` 2 | kind 0x1B state 0 (D_0034C168): at timer 10 spawns the cast effect, below 2 plays the launch sound and enters state 1 for 45 frames, as the other spell charges |
| 2026-12-10 | `001880B8` | `func_001880B8` - -> `SpinSpell_Fly` 1 | kind 0x1B state 1: moves the spell, emits a dual burst on a hit and spawns a sprite each frame whose model yaw turns with the timer (a spinning spell) |
| 2026-12-10 | `00187F78` | `func_00187F78` - -> `SpinSpell_Init` 2 | kind 0x1B init (D_0034BB30): places the spell 96 ahead, binds its target and starts state 0 with a 10-frame timer, as the other spell inits; the kind of SpinSpell_Charge/Fly |
| 2026-12-10 | `00188350` | `func_00188350` - -> `MarkSpell_Charge` 1 | kind 0x1C state 0 (D_0034C170): the shared spell charge shape, starting a looping flight sound; its fly state marks the actor it hits (effect_w29_b_max_actor_mark) |
| 2026-12-10 | `00189990` | `func_00189990` - -> `HoverOrbSpell_Charge` 1 | kind 0x1E state 0 (D_0034C190): the shared charge shape with a 361-frame timer for the hovering orb state that follows |
| 2026-12-10 | `0018A3B0` | `func_0018A3B0` - -> `HoverOrbSpell_Land` 1 | kind 0x1E state 2: at timer 45 snaps the spell to the floor with a sound, then hits round it while the timer is 31 or more and runs three emitters |
| 2026-12-10 | `00189810` | `func_00189810` - -> `LobSpell_AimArc` 2 | solves the projectile launch angle asin(g*d/v^2)/2 (capped at 45 degrees) for the distance to effect_camera_spawn_pos and splits the speed into forward and vertical parts; called by kind 0x1D state 0 at launch |
| 2026-12-10 | `0018BEC0` | `func_0018BEC0` - -> `GlowPillarSpell_FadeIn` 1 | kind 0x27 state 0 (D_0034C1A8, the legacy pillar kind): draws the pillar sprite with its brightness rising over the 240 frames of the timer, then starts state 1 with a 520-frame timer and zero scale |
| 2026-12-10 | `0018C550` | `func_0018C550` - -> `RadialBurstSpell_Update` 1 | kind 0x29 update (D_0034BD68): turns the spell to six angles round a 160-unit circle and spawns 16 particles of kind 2 at each, with random fade and spread |
| 2026-12-10 | `0018A4D8` | `func_0018A4D8` - -> `BlastBoltSpell_Update` 1 | kind 0x21 update (D_0034BD68): flies with a looping sound and trail sprites and on a hit spawns a kind 0x22 spell (the blast) with its parameters |
| 2026-12-10 | `0018A8B0` | `func_0018A8B0` - -> `BlastBoltSpell_PickTrailPoint` 2 | picks a random angle round the reverse of the spell rot, wraps it, and returns that rot and the point 32 units along it from the spell; BlastBoltSpell_Update spawns a trail sprite there |
| 2026-12-10 | `0018B8E8` | `func_0018B8E8` - -> `TrailEmitter_Update` 1 | kind 0x25 update (D_0034BD68): in the first sub_timer frames of every max_timer frames (set by its init from the spawn parameters) spawns a flickering sprite at a random offset across the spell heading, spread over its work scale |
| 2026-12-10 | `0018BBA0` | `func_0018BBA0` - -> `BurstEmitter_Update` 1 | kind 0x26 update (D_0034BD68): spawns four sprites of kind 0x20 at random pitch and size from the spell, then one of kind 0x1A on the floor height its legacy init stored in state |
| 2026-12-10 | `0018AAE0` | `func_0018AAE0` - -> `BlastSpell_Update` 2 | kind 0x22 update (D_0034BD68), the blast BlastBoltSpell_Update spawns on a hit: each frame two blast sprites (0xA) round the reversed spell yaw and two sparks (0xE) |
| 2026-12-10 | `0018B3E8` | `func_0018B3E8` - -> `TargetOrbSpell_Burst` 1 | kind 0x24 state 1 (D_0034C1A0[1]): follows the target, ends on func_0017C738 == 0x100, otherwise plays se 0x1FD and bursts a cross of ring sprites (0x17), a flash (0x22) and 32 sparks (2) |
| 2026-12-10 | `00187640` | `func_00187640` - -> `ArcBurstSpell_Strike` 2 | kind 0x1A state 3 (D_0034C150[3]); same body as WaveSpell_Strike (target damage at timer 0x3C, flashes, spark burst at 0x2D, sparks pulled in from a sphere) with palettes 4/8 |
| 2026-12-10 | `00188AA8` | `func_00188AA8` - -> `MarkSpell_Hold` 1 | kind 0x1C state 2 (D_0034C170[2]), entered from state 1 on a hit (timer 0x78, effect_w29_b_max_actor_mark): looping se 0x1F6 and effect_w29_b_set_spell_faction at timer 0x60, sparkle sprites, at timer 1 stops the loop and bursts six sparks |
| 2026-12-10 | `00189A00` | `func_00189A00` - -> `HoverOrbSpell_Hover` 1 | kind 0x1E state 1 (D_0034C190[1]): bobs pos[1] on a sine of the frame counter, turns two angles (0x48/0x4C) and draws a glow (0x22) and three ring sprites (0x1F); a hit (func_0017C738) starts state 2 (HoverOrbSpell_Land) with timer 0x3D |
| 2026-12-10 | `001ADC70` | `func_001ADC70` - -> `LastingSpell_HoldTarget` 1 | State 2 of the lasting spell (D_0034C760): rings the target with eight particles from ui_menu_effect_calc_radial_offset while the timer runs, bursts sparks round the target at 0x348 and ends when effect_w33_c_follow_target_center loses it |
| 2026-12-10 | `001AE078` | `func_001AE078` - -> `LastingSpell_Burst` 1 | State 3 of the lasting spell (D_0034C760): spawns its eight particle kinds fanned over a 2 x 4 grid of directions, sized to the target |
| 2026-12-10 | `001AE2B0` | `func_001AE2B0` - -> `LastingSpell_TurnBack` 1 | State 4 of the lasting spell (D_0034C760), entered when the hit finds no target: turns the spell round (yaw + PI, pitch negated) and spawns a burst, as WhirlSpell_TurnBack |
| 2026-12-10 | `001AE4D8` | `func_001AE4D8` - -> `RankSpell_Launch` 1 | State 0 of the spell whose state table is D_0034C778 (init ring_cast_g_spell_b_init): spawns cast effect 0xE at timer 10, then plays sound 0x1F4 and starts the flight state for 101 frames (as FactionSpell_Launch) |
| 2026-12-10 | `001AE568` | `func_001AE568` - -> `RankSpell_Fly` 2 | State 1 of the spell of D_0034C778: runs the move step and func_0017C738, leaves a turning trail particle (0x1C) and two sparks (0x22); a 0x200 hit raises the target spell_rank to 600 through effect_w29_b_max_actor_rank, a hit then plays sound 0x205 and starts state 2 for 61 frames |
| 2026-12-10 | `001AED88` | `func_001AED88` - -> `LobSpell_Init` 1 | Init of a thrown spell: move speed 25, gravity 1, vertical speed 0, 300-frame timer; its update func_001AEDB8 sets the launch velocity at frame 300 and moves through the gravity step effect_spell_state_funcs[2] |
| 2026-12-10 | `001AEF90` | `func_001AEF90` - -> `BurstShotSpell_Init` 1 | Init of the spell updated by func_001AEFC0: gravity 0.16, burst scale 1, vertical speed 0, 120-frame timer |
| 2026-12-10 | `001AEFC0` | `func_001AEFC0` - -> `BurstShotSpell_Update` 1 | Moves the spell through the gravity step effect_spell_state_funcs[2] and func_0017C738; at frame 120 spawns four sparks (kind 0xC) a quarter turn apart round it, sized by the burst scale set in BurstShotSpell_Init |
| 2026-12-10 | `001AF870` | `func_001AF870` - -> `Spell_EmitChargeFlashes` 1 | Called by ring_w33_a_beam_charge_update with a point before an actor: at timer 0x46, 0x41 and 0x2D spawns the flash and ring particles (0x19, 0x17, 0x21) of the charge |
| 2026-12-10 | `001B0398` | `func_001B0398` - -> `WindBladeSpell_Update` 1 | Update between ui_panel_c_init_wind_blade and ui_panel_c_step_wind_blade (one retail unit): steps the blade with ui_panel_c_step_wind_blade, runs func_0017C738, grows the SpellWorkDrift scale by 0.1 and spawns a spinning particle (kind 4) |
| 2026-12-10 | `00193300` | `func_00193300` - -> `OrbSpell_EmitBeam` 2 | Same body as WaveSpell_EmitBeam: a beam particle (kinds 0xB/0x2B) from one point toward another when they are 50 or more apart; the orb spell ring (OrbSpell_SpawnRing) calls it. |
| 2026-12-10 | `0018E290` | `func_0018E290` - -> `TrapSpell_AwaitTrigger` 2 | Trap spell state 1: glows until an actor touches it (func_0017C738 hit 1/0x100/0x200), then state 2 and marks the target; ends on a ground hit. |
| 2026-12-10 | `00190D78` | `func_00190D78` - -> `GroundRushSpell_Burst` 2 | Ground rush spell state 2 (after GroundRushSpell_Run): stops the loop sound, plays SE 0x1FF and spawns its puffs, sparks and flakes. |
| 2026-12-10 | `0018E7B0` | `func_0018E7B0` - -> `TrapSpell_Spring` 2 | Trap spell state 2, set by TrapSpell_AwaitTrigger when an actor touches the trap: its sparks and burst; at timer 1 stops the loop sound and plays SE 0x1F8. |
| 2026-12-10 | `0018F298` | `func_0018F298` - -> `LatchSpell_Fly` 2 | Latch spell state 1 (between LatchSpell_Charge and LatchSpell_Cling): runs the move step, bobs the spell and draws two turning sprites; a hit (func_0017C738) starts state 2 with timer 0x12D, marks the target and plays SE 0x209. |
| 2026-12-10 | `00193C10` | `func_00193C10` - -> `StormSpell_Strike` 2 | Storm spell state 1 (StormSpell_Charge sets state 1, timer 0x141): every 15 frames a bolt (0x77) at a random point 50-300 from the spell with SE 0x211, burst, splash and a hit test; at timer 1 state 2 (StormSpell_FadeOut). |
| 2026-12-10 | `00199760` | `func_00199760` - -> `BoltSpell_Fly` 2 | State 0 of the bolt spell (D_0034C2C0[0]): runs the move step, draws two pulsing sprites (0x21, 0x22) that shrink over its last 16 frames; a hit (func_0017C738) starts state 1 with timer 2. |
| 2026-12-10 | `00199AE0` | `func_00199AE0` - -> `BoltSpell_Burst` 2 | State 1 of the bolt spell (D_0034C2C0[1], entered from BoltSpell_Fly on a hit): a flash (0x22) and six sparks (0xC) spread round a full turn. |
| 2026-12-10 | `001B42B0` | `func_001B42B0` - -> `SparkShotSpell_Init` 1 | Init of the spell updated by func_001B42E0 (update table): gravity 0.16, burst scale 1, vertical speed 0, 120-frame timer, as BurstShotSpell_Init |
| 2026-12-10 | `001B42E0` | `func_001B42E0` - -> `SparkShotSpell_Update` 1 | Moves the spell through the gravity step and func_0017C738; at frame 120 spawns four sparks (kind 0xC) at random headings from its position, sized by the burst scale |
| 2026-12-10 | `001B77B8` | `func_001B77B8` - -> `StarShotSpell_Init` 1 | Init of the spell updated by func_001B77E8 (update table): gravity 0.16, burst scale 1, vertical speed 0, 120-frame timer |
| 2026-12-10 | `001B77E8` | `func_001B77E8` - -> `StarShotSpell_Update` 1 | Moves the spell through the gravity step and func_0017C738; at frame 120 spawns eight sparks (kind 0xC) an eighth turn apart round it, sized by the burst scale |
| 2026-12-10 | `001B4DA8` | `func_001B4DA8` - -> `HaloBoltSpell_Init` 1 | Init table entry of the kind whose states (D_0034C838) launch it, fly it and end in a ring of 24 sprites: offsets it forward, binds the target, starts state 0 |
| 2026-12-10 | `001B6610` | `func_001B6610` - -> `BrightBoltSpell_Init` 1 | Init table entry of the kind whose states (D_0034C850) launch, fly and burst it: offsets it forward, binds the target, starts state 0 |
| 2026-12-10 | `001B6288` | `func_001B6288` - -> `HeldOrbSpell_Init` 1 | Init of the spell updated by HeldOrbSpell_Update: offsets it forward, binds the target, 200-frame timer, sets flag 0x10000 |
| 2026-12-10 | `001B62E8` | `func_001B62E8` - -> `HeldOrbSpell_Update` 1 | Holds the orb in front of its owner (ui_w36_j_spell_align_to_target) scaled by the charge at work 0x4C; at full charge it flies and spawns kind 0x10 on impact (ui_w36_j_spell_spawn_impact); at zero it ends |
| 2026-12-10 | `00186D70` | `func_00186D70` - -> `ArcBurstSpell_Init` 2 | Init of spell kind 0x1A (D_0034BB30), whose strike state is ArcBurstSpell_Strike; same body as WaveSpell_Init |
| 2026-12-10 | `001835E0` | `func_001835E0` - -> `ChargeOrbSpell_Init` 1 | Init of spell kind 0xF (D_0034BB30): fall speed 25, gravity 1 and a charge of 0.1 that ChargeOrbSpell_Update grows the orb by |
| 2026-12-10 | `00183618` | `func_00183618` - -> `ChargeOrbSpell_Update` 1 | Update of spell kind 0xF (D_0034BD68): while charging it sits between two bones of its caster scaled by the charge, at full charge it is thrown and falls, spawning kind 0x10 on impact |
| 2026-12-10 | `00184830` | `func_00184830` - -> `ClusterSpell_Update` 2 | Update of spell kind 0x15 (D_0034BD68), whose init is effect_w34_c_cluster_spell_init: hit test for five frames, then one of its bursts (D_0034C130) picked at random |
| 2026-12-10 | `00184930` | `func_00184930` - -> `ClusterSpell_BurstGlow` 1 | Entry of the kind 0x15 burst table: a palette-0 glow, a yellow flash and two randomly turned palette-4 sprites at the given point |
| 2026-12-10 | `00184C18` | `func_00184C18` - -> `ClusterSpell_BurstPuffs` 1 | Entry of the kind 0x15 burst table: three to five grey puffs and sparks scattered round the given point |
| 2026-12-10 | `001833F0` | `func_001833F0` - -> `CastGlow_Update` 2 | Update of spell kind 0xE, which the charge states of the ring spells spawn (SpinSpell_Charge, MarkSpell_Charge, ...) with their palette in params.life (kept as max_timer by its init): glows in that palette every 4 frames, a grey puff at timer 0x14 |
| 2026-12-10 | `00182F00` | `func_00182F00` - -> `CastRing_Update` 1 | Update of spell kind 0xC, the cast effect BoltStormSpell_Update spawns with its palette in params.life (kept as max_timer by effect_emit_d_spell_a_init): at timer 5 a spinning ring in that palette and a grey glow, at timer 1 a smaller grey glow |
| 2026-12-10 | `00183170` | `func_00183170` - -> `SmallCastRing_Update` 1 | Update of spell kind 0xD (spawned by func_0017FCE8): CastRing_Update with a shorter, smaller palette ring at timer 5 and a blue glow at timer 1 |
| 2026-12-10 | `001845B8` | `func_001845B8` - -> `DustRing_Update` 1 | Update of spell kind 0x14 (spawned by entity_w46_h_spawn_spell_params with count, life and speed; init effect_w34_c_wave_spell_init): spawns max_timer brown particles fanned round the spell at the floor height |
| 2026-12-10 | `001823F0` | `func_001823F0` - -> `FloatOrbSpell_Fly` 1 | State 1 of spell kind 0xB (D_0034C120, init effect_emit_f_orb_d_init): moves by the 3D move step bobbing on a sine of the frame counter with a palette-1 glow and two sparks; a hit or the end of its time plays sounds 0x200/0x201 and starts state 2 |
| 2026-12-10 | `00181EF8` | `func_00181EF8` - -> `GreenOrbSpell_Linger` 1 | State 2 of spell kind 0xA (D_0034C110, init effect_emit_f_orb_c_init; state 0 spawns a ring of green particles): stays in place with a hit test every frame, at timer 60 bursts grey dust and 24 green sparks |
| 2026-12-10 | `00183948` | `func_00183948` - -> `ImpactBurst_Update` 2 | Update of spell kind 0x10, which Spell_FallAndSpawnImpact spawns where a falling spell lands (init effect_emit_d_burst_init, 60 frames): a looping sound, and at timer 0x3C a flash, a spark and up to eight beams cast outward along the floor |
| 2026-12-10 | `00183EE0` | `func_00183EE0` - -> `ArcBolt_Update` 1 | Update of spell kind 0x12 (init effect_emit_d_arc_init copies the spawn params over the record; spawned by effect_emit_d_beam_update): steps sub_timer segments a frame along its angles drawing one sprite each, and at random branches into a thinner kind 0x12 turned by ring_act_steer_target |
| 2026-12-10 | `00185DB0` | `func_00185DB0` - -> `BurstOrbSpell_Update` 2 | Update of spell kind 0x18 (D_0034BD68): moves by the state table, glows for 400 frames (fading in over the first 60 and out over the last 60), every 32 frames sets off burst_orb_spell_bursts[0] at a random point 32-96 ahead of it and, 16 frames later, at itself |
| 2026-12-10 | `00186258` | `func_00186258` - -> `BurstOrbSpell_Burst` 1 | burst_orb_spell_bursts[0], set off by BurstOrbSpell_Update: sound 0x202 at the orb, a flash, two spinning flares, a spark and two smoke puffs at the given point |
| 2026-12-10 | `001856F0` | `func_001856F0` - -> `ShockwaveRing_Update` 2 | Update of spell kind 0x17 (entity_spawn_effect_simple(0x17, ...) spawns it): flat ring sprites (0x17, pitch 90 degrees) sized by SpellWorkScale.scale at timer 0, 12 and 24 and two flashes at 40; two ring puffs 50-200 out at timers 10-13; from timer 39 a ring of eight sparks (2) thrown outward each frame |
| 2026-12-10 | `001866F8` | `func_001866F8` - -> `ForwardShockwave_Update` 2 | Update of spell kind 0x19, the larger sibling of ShockwaveRing_Update (kind 0x17): four ring puffs 250-550 out at timers 0-3, two flat ring flashes and a wave (0x24) along its yaw at timer 40, and from timer 36 six flares (0x22) a frame thrown backward along its yaw within PI/8 either side |
| 2026-12-10 | `00182720` | `func_00182720` - -> `FloatOrbSpell_SpinRings` 2 | Kind 0xB state 2 (FloatOrbSpell_Fly sets state 2, timer 0x12D): on its first frame (timer 0x12C) a burst of eight smoke puffs and 24 sparks; then five ring sprites turning about the orb at periods 60, 96, 128, 256 and 384 frames, 4 to 6 across and growing in over the first 30 frames, fading in over the first 120 and out over the last 60 (the timer counts down) |
| 2026-12-10 | `00184E68` | `func_00184E68` - -> `RadialShockwave_Update` 2 | Update of spell kind 0x16, sibling of ShockwaveRing_Update (0x17) and ForwardShockwave_Update (0x19): flat rings at timers 0, 12 and 24, four ring puffs 150-400 out at timers 0-3, two ring flashes and a wave (0x23) at timer 40, and from timer 36 six flares (0x22) and six rising smoke trails (0xC) a frame thrown in all directions |
| 2026-12-10 | `00186E28` | `func_00186E28` - -> `ArcBurstSpell_Fly` 1 | Kind 0x1A state 1 (D_0034C150[1]): moves by the state table with two points orbiting it joined by beams (Spell_OrbitPointPair, Spell_EmitBeam); on contact it expires (wrong faction, lost target or wall hit 0x100), sets timer 1 when ring_cast_f_probe_max_height finds room, else enters state 2 with timer 0xD3 and marks the target |
| 2026-12-10 | `001AEDB8` | `func_001AEDB8` - -> `LobSpell_Fly` 1 | Update of the thrown spell LobSpell_Init sets up: at frame 300 sets the launch velocity (ring_w33_a_set_launch_vel), moves through the gravity step effect_spell_state_funcs[2], ends with SE 0x1773 on landing or on a func_0017C738 hit, else spawns its trail particle (kind 0x8E) |
| 2026-12-10 | `0012A450` | `func_0012A450` - -> `ItemDrop_Spawn` 2 | Takes a free item_drops slot, copies the stage item model whose model_id matches into its model at pos/rot and builds its world matrix; kind 1 drops it to the floor height (func_00121438); ItemDrop_Update in the same unit updates these drops |
| 2026-12-10 | `001B86C0` | `func_001B86C0` - -> `SeekSpell_HoverAroundCaster` 2 | Eases the spell toward a point 384 units from the camera or its caster along its own angles, wobbling the angles; returns -1 when the caster is gone; called by the seek update of a seek-type spell |
| 2026-12-10 | `001B8958` | `func_001B8958` - -> `SeekSpell_EmitGlow` 2 | Spawns the two glow sprites (kinds 0x62, 0x63) at the spell, scaled up over its first 60 frames; called every frame by SeekSpell_Chase |
| 2026-12-10 | `001B8AF0` | `func_001B8AF0` - -> `SeekSpell_TrackTarget` 3 | Turns the spell toward its target spell; returns 1 and drops the target when it is gone or out of range of the camera, 2 when within 96 units, else 0 |
| 2026-12-10 | `001B9338` | `func_001B9338` - -> `Spell_BlendCycleColor` 3 | Writes into color the blend of two neighbouring entries of spell_color_cycle chosen by the spell timer (20 frames per step, 60 per cycle) |
| 2026-12-10 | `001B9458` | `func_001B9458` - -> `Spell_EmitSpark` 2 | Spawns one particle (kind 1) with fixed warm colours at a random point 32-128 units around the spell, life 15-19; spark spells call it each frame |
| 2026-12-10 | `001B96C0` | `func_001B96C0` - -> `Spell_EmitPaletteSpark` 2 | Same spawn as Spell_EmitSpark but coloured from spell palette entry 0xA via menu_spell_get_palette_color |
| 2026-12-10 | `001BAB58` | `func_001BAB58` - -> `Ui_DrawGreyPulse` 2 | When enabled, draws a fullscreen grey (0xA0) quad whose alpha pulses with the D_001FFB06 counter, like its neighbours ui_w28_j_draw_pulse_yellow/magenta |
| 2026-12-10 | `001BABE8` | `func_001BABE8` - -> `Actor_ApplyHitDamage` 3 | Subtracts the pending hit_damage from health, clamped so health does not go below zero |
| 2026-12-10 | `001BAC18` | `func_001BAC18` - -> `Actor_UpdateCulling` 2 | Hides an actor beyond its range_sq from the camera (flags 0x43, out-of-range callback once) and otherwise follows its stage model visibility, calling on_in_range when it comes back |
| 2026-12-10 | `001BAE58` | `func_001BAE58` - -> `Actor_UpdateRangeCallbacks` 2 | For every active actor slot, updates its range flag (actor_update_range_flag) and calls its out-of-range (unk_E0) or in-range callback; called from the stage reset |
| 2026-12-10 | `001BAF58` | `func_001BAF58` - -> `Player_InitStats` 2 | Sets the new-game player state: level 1, next_exp from level_exp_table, 64 HP, no MP, default options, cleared element levels; then recomputes element power; called from System_Init |
| 2026-12-10 | `001BB1D8` | `func_001BB1D8` - -> `Ring_GetElemBonus` 3 | Fills seven s16 with half of the ring definition elem_power values of ring_id |
| 2026-12-10 | `001BB250` | `func_001BB250` - -> `Accessory_GetElemBonus` 3 | Fills seven s16 with half of ring_info_table[accessory_id].elem_power |
| 2026-12-10 | `001BF688` | `func_001BF688` - -> `ScriptOp_GetCameraDistanceSq` 3 | Writes the squared XZ distance from game_camera to the point in its first and third arguments to its output argument. |
| 2026-12-10 | `001BF7C8` | `func_001BF7C8` - -> `ScriptOp_OpenMenu` 2 | Sets GameWork.menu_request to 1, which main runs as the item and ring menu (func_0016E638 resets the menu pages), and finishes when the menu clears it. |
| 2026-12-10 | `001BFA50` | `func_001BFA50` - -> `ScriptOp_OpenShop` 2 | Sets GameWork.menu_request to 0xA, which main runs as the screen of func_001750F0 (item and weapon types, gems owned and needed), and finishes when it is cleared. |
| 2026-12-10 | `001BFF48` | `func_001BFF48` - -> `ScriptOp_SpinPropX` 3 | Adds its angle operand (degrees, converted once) to rot[0] of a stage prop every frame, wrapping to -PI..PI, for the given number of frames. |
| 2026-12-10 | `001BFFF8` | `func_001BFFF8` - -> `ScriptOp_SpinPropY` 3 | Adds its angle operand (degrees, converted once) to rot[1] of a stage prop every frame, wrapping to -PI..PI, for the given number of frames. |
| 2026-12-10 | `001C00A8` | `func_001C00A8` - -> `ScriptOp_SpinPropZ` 3 | Adds its angle operand (degrees, converted once) to rot[2] of a stage prop every frame, wrapping to -PI..PI, for the given number of frames. |
| 2026-12-10 | `001BF700` | `func_001BF700` - -> `ScriptOp_SetSavedCameraAnchor` 2 | Sets save_camera_anchor_backup from its operands, the copy script_op_apply_camera_anchor later makes the live anchor. |
| 2026-12-10 | `001BF8E0` | `func_001BF8E0` - -> `ScriptOp_SetLookAtTarget` 1 | Sets the target position and two speeds of the player_render_work look-at block from its operands and marks it started. |
| 2026-12-10 | `001C0418` | `func_001C0418` - -> `ScriptOp_SpawnParticle` 3 | Calls Particle_Spawn with its kind operands and position, velocity, scale and colour vectors built from the rest. |
| 2026-12-10 | `001C04D8` | `func_001C04D8` - -> `ScriptOp_SetParticleParams` 3 | Copies its eight integer operands into effect_particle_params and its eight float operands into effect_particle_extra. |
| 2026-12-10 | `001C0158` | `func_001C0158` - -> `ScriptOp_SpinEntityX` 3 | Adds its angle operand (degrees, converted once) to rot[0] of the script target entity every frame, wrapping to -PI..PI, for the given number of frames. |
| 2026-12-10 | `001C0208` | `func_001C0208` - -> `ScriptOp_SpinEntityY` 3 | Adds its angle operand (degrees, converted once) to rot[1] of the script target entity every frame, wrapping to -PI..PI, for the given number of frames. |
| 2026-12-10 | `001C02B8` | `func_001C02B8` - -> `ScriptOp_SpinEntityZ` 3 | Adds its angle operand (degrees, converted once) to rot[2] of the script target entity every frame, wrapping to -PI..PI, for the given number of frames. |
| 2026-12-10 | `001C0A90` | `func_001C0A90` - -> `ScriptCameraAim_GetRemainingSq` 2 | Returns the sum of the squared pitch and yaw differences, each wrapped to -PI..PI, between game_camera.rot and the aim command target angles. |
| 2026-12-10 | `001C0B28` | `func_001C0B28` - -> `ScriptOp_MoveEntityBy` 3 | Adds its three float operands to the script target entity position each frame for the given frame count, stepping the model when its flag operand is set. |
| 2026-12-10 | `001C0EE8` | `func_001C0EE8` - -> `ScriptOp_TurnEntityToCamera` 3 | Turns the script target entity yaw toward atan2 of the camera position over the given frames, then snaps to that yaw (the save_card_b_rotate_entity_yaw shape). |
| 2026-12-10 | `001C0690` | `func_001C0690` - -> `ScriptCameraAim_Start` 2 | Turns a delta from the camera into target pitch and yaw (atan2), stores per-frame steps scaled to the speed operand and returns 1 when the camera already points there. |
| 2026-12-10 | `001C0900` | `func_001C0900` - -> `ScriptCameraAim_Step` 2 | Adds the aim command pitch and yaw steps to game_camera.rot each frame and snaps to the target when ScriptCameraAim_GetRemainingSq is within the tolerance operand. |
| 2026-12-10 | `001C05E8` | `func_001C05E8` - -> `ScriptOp_AimCameraAtEntity` 3 | Starts a camera aim at the script target entity position (minus a height operand) with ScriptCameraAim_Start, then steps it with ScriptCameraAim_Step. |
| 2026-12-10 | `001BF418` | `func_001BF418` - -> `ScriptOp_RestoreStageColors` 2 | Copies stage_fog_color back into stage_control and rebuilds the four GS clear RGBAQ words from stage_clear_color, both filled at stage load by func_00118FF8. |
| 2026-12-10 | `001C16C0` | `func_001C16C0` - -> `CdArchive_ReadEntry` 3 | sets the busy count and active entry, calls sceCdRead at the archive base LSN plus entry offset for the entry sector count into the buffer, optionally sceCdSync then clears the busy state |
| 2026-12-10 | `001C1928` | `func_001C1928` - -> `McSave_UpdateScreen` 2 | called each frame by the save and load menus; clears the busy icon, runs the handler for mc_save_work.current_op, draws the Load/Save Data failed prompt, pumps sceMcSync and returns -1 on cancel, 1 when finished |
| 2026-12-10 | `001C1CA8` | `func_001C1CA8` - -> `McSave_CheckDirectory` 2 | returns 10000 for no card, 20000 for a card of the wrong type, else requests the card directory with McSave_RequestDir and maps the libmc result to the next screen state, storing the file count |
| 2026-12-10 | `001C1E38` | `func_001C1E38` - -> `McSave_WatchPorts` 2 | called from main and the main loop; alternates between the two card ports, requests card info, records whether a formatted card is present and its free space, bumps op_seq after each port |
| 2026-12-10 | `001C0BB8` | `func_001C0BB8` - -> `ScriptOp_WalkEntityToPoint` 2 | turns the target entity toward the point in operands 8 and 9 by the operand 5 angle step, moves it forward by the operand 3 speed with operand 2 and 4 ramp-ups, inside the operand 10 radius slides it onto the point (mode 1) or stops (mode 2), ends after the operand 6 frame count |
| 2026-12-10 | `001BF840` | `func_001BF840` - -> `ScriptOp_AdvanceEntityAnim` 2 | steps the target entity model with func_001132B0 once, then again until tex_ops_c_is_anim_finished when operand 2 is -1, else operand 2 minus one more times, all in one frame |
| 2026-12-10 | `001BF940` | `func_001BF940` - -> `ScriptOp_ShowItemModel` 1 | points player_render_work.unk_F8 at stage_item_model_slots[operand 0], stores the slot in unk_160, sets unk_161 to 0xFF, pauses the clock and sets the camera anchor flag to 2 |
| 2026-12-10 | `0017D0B8` | `func_0017D0B8` - -> `Spell_AllocSlot` 3 | returns the first menu_spell_slots entry whose active id is 0 and its 1-based slot id, NULL when all 0x200 are in use |
| 2026-12-10 | `00181210` | `func_00181210` - -> `OrbBoltSpell_Init` 2 | entry 8 of the spell init table D_0034BB30 (kind 8, whose update is effect_emit_f_orb_a_update); binds the target and starts 32 back along its direction like BoltSpell_Init |
| 2026-12-10 | `0017DC30` | `func_0017DC30` - -> `SpiralBoltSpell_Launch` 1 | state 0 of spell 0 (D_0034C0E0): spawns the cast effect 0xE at timer 0xA, then plays the launch sound and starts the flight |
| 2026-12-10 | `0017DCC0` | `func_0017DCC0` - -> `SpiralBoltSpell_Fly` 1 | state 1 of spell 0: moves, tests hits (sound 0x1F5 and the burst state on a hit) and trails sprites whose roll turns with the frame counter |
| 2026-12-10 | `0017E1C8` | `func_0017E1C8` - -> `SpiralBoltSpell_Burst` 1 | state 2 of spell 0: at timer 0x1E clears its faction and scatters 24 sparks and 4 puffs |
| 2026-12-10 | `0017E610` | `func_0017E610` - -> `HoldBoltSpell_Launch` 1 | state 0 of spell 1 (D_0034C0F0): spawns the cast effect 0xE at timer 0xA, then plays the launch sound and starts the flight (BoundSpell_Launch with another timer) |
| 2026-12-10 | `0017ED40` | `func_0017ED40` - -> `HoldBoltSpell_Hold` 1 | state 2 of spell 1, entered when the flight hits and marks the target: glows at the spell, starts a sound loop and sparks at timer 0x3C, ends it with floor splashes at timer 1 (as BoundSpell_Hold) |
| 2026-12-10 | `0017FCE8` | `func_0017FCE8` - -> `FanSpell_Update` 1 | update of spell 4 (D_0034BD68[4]): spawns the cast effect 0xD at timer 0x28, then from timer 24 down every eighth frame spawns a spell 5 at its position, its yaw stepped by a quarter pi each time and given its own parameters |
| 2026-12-10 | `0017FAF0` | `func_0017FAF0` - -> `TripleRingSpell_Update` 1 | update of spell 3 (D_0034BD68[3]), whose init leaves it one frame: spawns two ring sprites (0x17) and a flare (0x22) of three sizes at its position |
| 2026-12-10 | `00181578` | `func_00181578` - -> `OrbBoltSpell_Impact` 1 | state 2 of spell 8 (D_0034C100), which effect_emit_f_orb_a_fly enters on a hit: clears its faction, spawns a flash and six sparks round the point (as BoltSpell_Burst) |
| 2026-12-10 | `00181CA8` | `func_00181CA8` - -> `GreenOrbSpell_Fly` 1 | state 1 of spell 0xA (D_0034C110): moves, bobs its height with the frame counter and draws its orb sprite; on a hit or at timer 1 plays sounds 0x200 and 0x201 and enters GreenOrbSpell_Linger (state 2, timer 0x3D) |
| 2026-12-10 | `0017CD20` | `func_0017CD20` - -> `Spell_FindNearestOfTeam` 2 | returns the active spell nearest to pos (and its distance) among those whose team bits (flags 0x300) equal team, skipping self and the special spells; the seek spell takes it as its target |
| 2026-12-10 | `0017C3D8` | `func_0017C3D8` - -> `Spell_SteerToTarget` 2 | the homing step of menu_spell_move_3d: while timer < max_timer turns the spell toward its target actor (mid-height) or, for team 2, the camera, at most PI / meta->turn_rate a frame; returns 1 when a team-1 spell has lost its target |
| 2026-12-10 | `0017C500` | `func_0017C500` - -> `Spell_FindAimedActor` 2 | of the active actors (D_0034C320) within PI/8 pitch and PI/4 yaw of the camera view returns the nearest (distance less its radius, also written to out_dist); the casters take it as the target of a new spell |
| 2026-12-10 | `0017D408` | `func_0017D408` - -> `Spell_CheckInView` 2 | returns -1 when the camera-to-spell pitch is off by more than PI/8 or the yaw by more than PI/4, 0 otherwise; writes the camera distance; callers pick the nearest spell in view |
| 2026-12-10 | `00180228` | `func_00180228` - -> `SparkBurstSpell_Update` 2 | entry 6 of the spell update table D_0034BD68; the fan bolt (spell 5) starts spell 6 at the actor it strikes; flashes a ring while its timer runs, sparks at frame 100, smoke near its end, random motes |
| 2026-12-10 | `00181AF0` | `func_00181AF0` - -> `GreenOrbSpell_Launch` 2 | state 0 of the green orb (D_0034C110[0], before GreenOrbSpell_Fly and _Linger): spawns a ring of 16 sprites at the spell and moves it to state 1 with timer 0x79 |
| 2026-12-10 | `00180228` | `SparkBurstSpell_Update` 2 -> `FanBoltStrike_Update` 2 | entry 6 of the spell update table D_0034BD68; the fan bolt (spell 5) starts spell 6 at the actor it strikes; flashes a ring while its timer runs, sparks at frame 100, smoke near its end, random motes |
| 2026-12-10 | `001BCD68` | `func_001BCD68` - -> `Script_FillWords` 3 | stores the value into count consecutive words; the script VM clears a command slot and its work area with it |
| 2026-12-10 | `001BCDA0` | `func_001BCDA0` - -> `Script_InitVms` 3 | points every script VM at the given code, clears its script id and first command, resets the run counter and rebinds the variable tables |
| 2026-12-10 | `001BDAC0` | `func_001BDAC0` - -> `Script_ReadOperand` 3 | decodes one operand word by its low byte: immediate, or a table/local/global variable read; sets the VM error flag otherwise |
| 2026-12-10 | `001BE4D8` | `func_001BE4D8` - -> `Script_LoadBgmPack` 2 | frees the stage BGM, reads CD entry 0x708 + args[0] into the arena, waits for the read, queues it as the BGM pack and waits for the load |
| 2026-12-10 | `001BE5A0` | `func_001BE5A0` - -> `Script_LoadStageBgmPack` 2 | the Script_LoadBgmPack steps for the BGM pack the stage header names (bgm_kind) |
| 2026-12-10 | `001BE678` | `func_001BE678` - -> `Script_PlayStream` 2 | starts stream slot args[0]/args[1] once, then waits for the stream command and resumes the stream |
| 2026-12-10 | `001BE770` | `func_001BE770` - -> `Script_BindModelTables` 2 | points script variable tables 1-4 at the stage, prop, actor and item model arrays; Script_InitVms calls it |
| 2026-12-10 | `001BF198` | `func_001BF198` - -> `Script_ClearFadeColor` 2 | takes GameWork unk_21D/unk_21E from their values at the start down to zero over args[0] frames, then clears unk_21C: the reverse of script_op_fade_color_lerp |
| 2026-12-10 | `001BF290` | `func_001BF290` - -> `Script_SetFogColor` 2 | writes args[0..2] as the RGB of the four GS clear RGBAQ registers and StageFog red/green/blue |
| 2026-12-10 | `001BEB18` | `func_001BEB18` - -> `Script_MoveCameraTo` 2 | sets PlayerRenderWork.cam_path (active, target args0-2, speeds), ramps the speed and turn speed by the distance and angle to the target, stops when the camera is within 1 of it (and facing the look-at point) or stuck for 600 frames |
| 2026-12-10 | `001BF038` | `func_001BF038` - -> `Script_SwingBone` 2 | holds bone args[2] of the target entity from animation (skip_anim), moves its rot[0] by 2*args[3]/args[4] down for half of args[4] frames and up for the rest, then restores the angle |
| 2026-12-10 | `001BBD78` | `func_001BBD78` - -> `Stage_PushOverlayQueue` 2 | inserts kind + 1 at the front of GameWork.overlay_queue, moving it up if present, else shifting the others down; stage_shift_overlay_queue removes from the same queue |
| 2026-12-10 | `001BBF40` | `func_001BBF40` - -> `Player_GainExp` 3 | adds exp (x1.2 with mode flag 0x400), levels up while the gain reaches next_exp (level_exp_table): max HP/MP and element levels grow, Level up! message once |
| 2026-12-10 | `001BD4C0` | `func_001BD4C0` - -> `Script_EvalCondition` 3 | evaluates the count comparisons of a script condition (float when either operand has type 6), joins them with or (mode 0) or and, stores the code pointer and returns the jump offset when false |
| 2026-12-10 | `0017A298` | `func_0017A298` - -> `RingSelectBar_Show` 2 | Restarts ring_select_bar.timer (0xB4, or 0xA4 when already shown) and syncs its slot with the selected ring, clearing the charge on a change |
| 2026-12-10 | `0017B708` | `func_0017B708` - -> `HudMessage_Add` 3 | Takes the first free line of hud_messages and fills it with the text and colour, 0xAA frames, no fade |
| 2026-12-10 | `0017B788` | `func_0017B788` - -> `HudMessage_AddPrefixed` 2 | Like HudMessage_Add but formats the text behind the font control byte 1 and shows it 0x80 frames |
| 2026-12-10 | `0017BBB8` | `func_0017BBB8` - -> `Hud_Reset` 2 | Closes the message window and ring select bar, clears every message line, the ring charge and the regeneration frame count; called from main |
| 2026-12-10 | `0017BC40` | `func_0017BC40` - -> `Hud_ClearOverlays` 2 | Closes the message window and ring select bar and clears every message line; the script reset command calls it |
| 2026-12-10 | `00176A98` | `func_00176A98` - -> `RingCharge_Update` 3 | Counts the equipped ring charge up to its charge time (from the ring definition, scaled by mode flag 0x100) and keeps game_work ring_charge in percent; -1 while status 2 lasts |
| 2026-12-10 | `0017BCB8` | `func_0017BCB8` - -> `MessageWindow_Update` 3 | Opens, closes and fades message_window, advances its entries by button or timer, steps the command kinds (text, wait, speed) and draws the frame and text each frame |
| 2026-12-10 | `001C20E8` | `func_001C20E8` - -> `McSave_CheckCard` 3 | first state of McSave_UpdateScreen: shows the Checking MEMORY CARD(PS2) prompt and maps the sceMcGetInfo result to the next screen state |
| 2026-12-10 | `001C2258` | `func_001C2258` - -> `McSave_PollCardInfo` 2 | issues sceMcGetInfo through McSave_RequestCardInfo, returns -1 while it is pending, then the error screen state for a removed or changed card; called by the later card states |
| 2026-12-10 | `001C46C8` | `func_001C46C8` - -> `McSave_ShowNoSpace` 3 | draws the Not enough space for save / Min. 100KB needed prompt and returns -1 when the confirm button is pressed (state 30000 of McSave_UpdateScreen) |
| 2026-12-10 | `001C4EB0` | `func_001C4EB0` - -> `McSave_RunUnformat` 3 | issues sceMcUnformat through McSave_UnformatCard, waits for sceMcSync, returns -1 on success and 3000 on an error result |
| 2026-12-10 | `001C4E00` | `func_001C4E00` - -> `McSave_UpdateUnformat` 2 | one frame of the unformat session: runs McSave_RunUnformat while current_op is 0, polls sceMcSync, returns -1 once the unformat finished |
| 2026-12-10 | `001C4838` | `func_001C4838` - -> `SaveData_PackBuffer` 3 | zeroes stage_asset_buf_a and copies into it the same game state arrays SaveData_UnpackBuffer restores, then sets the valid byte; called by the save state before the file write |
| 2026-12-10 | `001C4240` | `func_001C4240` - -> `McSave_ShowCardSwitched` 3 | draws the MEMORY CARD(PS2) switched prompt (with Load failed, Validity of data not guaranteed or Check again) and returns the button result; state 1000 of McSave_UpdateScreen |
| 2026-12-10 | `001C4390` | `func_001C4390` - -> `McSave_ShowCardRemoved` 2 | draws Please insert MEMORY CARD(PS2), No MEMORY CARD(PS2) detected or MEMORY CARD(PS2) removed by session state; states 2000 and 10000 of McSave_UpdateScreen |
| 2026-12-10 | `001C53D8` | `func_001C53D8` - -> `Movie_InitPlayback` 3 | sets up everything Movie_StopPlayback tears down: read buffer, display, video and audio decoders, output buffer and field packets, idle and decode threads, the file ("File open error") and the vblank / GIF DMA handlers (Sony ezmpeg initAll) |
| 2026-12-10 | `001C5188` | `func_001C5188` - -> `Movie_PlayStream` 3 | the movie play loop (Sony ezmpeg playMpeg): reads the file into the read buffer, demuxes it, starts display and audio once both are preset, lets the pad skip after 16 frames, then flushes the decoder; called by Movie_RunStream between Movie_InitPlayback and Movie_StopPlayback |
| 2026-12-10 | `00176F98` | `func_00176F98` - -> `MenuParticle_StepDrift` 2 | Menu particle step callback (step table entries 0 and 3): adds the velocity to the position, damps x/z by 0.99, scales y by 1.01 and lowers the alpha by 2 |
| 2026-12-10 | `0017B810` | `func_0017B810` - -> `HudMessage_Update` 2 | Draws the first active hud_messages entry centred at y 0xC0 with its fade and colour, fades it in over 16 frames and out under 0x33 frames left, frees it when the timer runs out, then moves active entries to the front |
| 2026-12-10 | `001C2B10` | `func_001C2B10` - -> `McSave_PickSlot` 2 | State 2 of McSave_UpdateScreen: polls the slot menu, stores choice - 1 as active_slot and in load mode refuses a slot whose slot_to_dir is -1 (empty) |
| 2026-12-10 | `001C2BB8` | `func_001C2BB8` - -> `McSave_ConfirmSlot` 3 | Draws the Save?/Load?/Overwrite? box with a Yes/No cursor; Yes returns state 4 (the save or load), No or cancel return state 2 (the slot list) |
| 2026-12-10 | `001C3CF0` | `func_001C3CF0` - -> `McSave_AskFormat` 3 | Shows MEMORY CARD(PS2) is not formatted. Do you wish to format? with a Yes/No cursor; Yes returns state 200 (the format), No or cancel state 300 |
| 2026-12-10 | `001C3EE8` | `func_001C3EE8` - -> `McSave_AskCheckAgain` 3 | Shows MEMORY CARD(PS2) must be formatted to save. Check MEMORY CARD(PS2) again? with a Yes/No cursor; Yes returns state 0 (the card check), No or cancel -1 (leave) |
| 2026-12-10 | `001C92D0` | `func_001C92D0` - -> `DebugPage_TuneLightMatrix` 3 | pad arrows rotate the 4x4 debug_tune_mask; held 0x1000/0x4000 add/subtract 0.001 to each selected element of D_001F5880, the matrix LightMatrix_BuildScaled copies |
| 2026-12-10 | `00115700` | `func_00115700` - -> `ModelPacket_SetColor` 2 | copies the given vector into the colour quadword of every vertex of every strip of the model packet; gfx_reset_all_model_colors passes its colour |
| 2026-12-10 | `00115800` | `func_00115800` - -> `ModelPacket_SetMeshColor` 2 | ModelPacket_SetColor restricted to one mesh index, the other meshes only skipped |
| 2026-12-10 | `00115968` | `func_00115968` - -> `ModelPacket_MirrorAxes` 2 | adds to every vertex position its product with 2*((0,0,0,1) - axis), negating the components whose axis entry is 1 |
| 2026-12-10 | `001132B0` | `func_001132B0` - -> `ModelAnim_StepActiveClip` 2 | Finds each bone's key in the active slot's track by the bank frame timer, Hermite-blends the bone rotation and position between that key and the next, then advances the bank timer and wraps it past the clip duration |
| 2026-12-10 | `00113920` | `func_00113920` - -> `ModelAnim_CopyPartVerts` 2 | Aligns the arena to 16, copies every part's vertex vectors (part_defs[i].verts, vert_count) into it and points bones[i].verts at the copy; returns the arena end |
| 2026-12-10 | `00112D30` | `func_00112D30` - -> `ModelAnim_BindPack` 2 | Takes a 0x110-byte AnimBank from the arena tail (16-aligned, zeroed), sets model->anim_bank, then binds each of the pack header's clip_count clips with func_001126A0 and returns the end |
| 2026-12-10 | `00111348` | `func_00111348` - -> `Actor_FindNearestInRange` 2 | Scans the stage active actor slots for a live actor (health > 0, model flag 4 clear) whose squared distance to pos is under range squared and smallest; writes sqrtf of it to out_dist and returns the slot, NULL when none |
| 2026-12-10 | `001122E8` | `func_001122E8` - -> `Texture_CaptureTableToSlot` 1 | Saves the GS area at 0x3C00/0x2240 to the scratchpad and stage_asset_buf_a+0x40000, uploads every chunk of the texture table, stores the result into the slot buffers D_002C48C0/D_002748C0 at slot, then loads the saved area back |
| 2026-12-10 | `001748E0` | `func_001748E0` - -> `LoadMenu_PickCard` 2 | draws the Load Data title, opens list menu 6 and stores the chosen memory card port before switching to the load screen |
| 2026-12-10 | `00174AD0` | `func_00174AD0` - -> `LoadMenu_Run` 2 | draws Load Data - MEMORY CARD Slot N and runs McSave_InitWork(port, 1) / McSave_UpdateScreen |
| 2026-12-10 | `00174C30` | `func_00174C30` - -> `SaveMenu_PickCard` 2 | draws the Save Data title, opens list menu 6 and stores the chosen memory card port before switching to the save screen |
| 2026-12-10 | `00174DC0` | `func_00174DC0` - -> `SaveMenu_Run` 2 | draws Save Data - MEMORY CARD Slot N and runs McSave_InitWork(port, 0) / McSave_UpdateScreen |
| 2026-12-10 | `00174F08` | `func_00174F08` - -> `ShopMenu_Init` 2 | clears the ring menu buffer, records the shop index, builds the list with ring_build_shop_list and sets up the five-row name list |
| 2026-12-10 | `001727D0` | `func_001727D0` - -> `StatusMenu_ShowDetail` 2 | draws the Status Detail title bar and slides the detail page (func_001694A0) in and out until cancel |
| 2026-12-10 | `00171880` | `func_00171880` - -> `RingMenu_UpdateMainList` 2 | opens list menu 0 and turns its five choices into the sub-menu states (lists 5, 1, 4), choice 9 closes |
| 2026-12-10 | `001734F8` | `func_001734F8` - -> `MagGemMenu_Update` 2 | draws the Mag Gems title, builds the list with ring_build_magic_list and shows the picked gem description |
| 2026-12-10 | `00172E30` | `func_00172E30` - -> `ItemsMenu_Update` 2 | draws the Items title, builds the list with sound_w47_e_build_item_list, sets the quick-use item and posts item_use_request |
| 2026-12-10 | `001731F0` | `func_001731F0` - -> `RingsMenu_Update` 2 | draws the Rings title, lists ring_build_owned_list entries by spell_entry_table name and shows the element panel |
| 2026-12-10 | `00173738` | `func_00173738` - -> `WeaponsMenu_Update` 2 | draws the Weapons title, lists sound_w49_a_build_ring_list(0) entries by ring_info_table name and shows the element panel |
| 2026-12-10 | `00171AA8` | `func_00171AA8` - -> `RingMenu_UpdateEquipList` 2 | runs list menu 1 and leaves for the equipped-ring labels (RingMenu_FormatEquippedLabels) or the accessory name screen |
| 2026-12-10 | `001741C8` | `func_001741C8` - -> `SoundMenu_Update` 3 | Draws the Sound Settings screen: stereo/mono output and the BGM and sound-effect volume bars. |
| 2026-12-10 | `00173A20` | `func_00173A20` - -> `OptionsMenu_Update` 3 | Draws the Options screen: walk effect, vibration, analog buttons and sensitivity, ring display, gauge visibility. |
| 2026-12-10 | `00126E40` | `func_00126E40` - -> `Stage_SpinProps` 3 | adds 0.005 to the yaw of stage props 0x35-0x44 each frame, wrapped to [-PI, PI]; a stage update table hook |
| 2026-12-10 | `00126F00` | `func_00126F00` - -> `Stage_SpawnViewParticle` 2 | spawns particle 0x5D/0x3B at a random distance up to 800 along the camera view direction, jittered 1200 in x and z; a stage update table hook |
| 2026-12-10 | `00126728` | `func_00126728` - -> `Stage_BobFloatingModels` 2 | moves stage models 0x236-0x272 up and down by a sine of the frame counter and animates the packets of models 0x236 and 0x2C9; a stage update table hook |
| 2026-12-10 | `00126828` | `func_00126828` - -> `Stage_CenterModelsOnCamera` 2 | puts stage models 0 and 1 at the camera x and z each frame, turns model 1 slowly and sets or clears their flags by the camera z; a stage update table hook |
| 2026-12-10 | `00126338` | `func_00126338` - -> `Stage_Update` 2 | calls stage_update_table[current_stage_id] each frame, then the item-use and examine buttons (func_0012AA70, func_001BCE20) and the turn of a sky model when stage_control asks; called from main |
| 2026-12-10 | `00123BA8` | `func_00123BA8` - -> `Model_IsBeyondRangeXZ` 3 | returns 1 when the point lies outside the square or the circle of the given radius around the model position in x/z, else 0 |
| 2026-12-10 | `001126A0` | `func_001126A0` - -> `ModelAnim_BindClip` 3 | Stores an animation clip in the next slot of the model anim bank, relocates its track keyframe offsets and links the bones from the track child/sibling offsets |
| 2026-12-10 | `001129B0` | `func_001129B0` - -> `ModelAnim_BindClipToNewBank` 3 | Allocates and zeroes an AnimBank from the arena cursor, then binds the clip as ModelAnim_BindClip does (keyframes always relocated) |
| 2026-12-10 | `00110CB0` | `func_00110CB0` - -> `TimeOfDay_UpdateLight` 3 | splits the clock frames into hour, minute, second and day, then (stage flag 0x120) blends the hourly sky colour table into the entity colour matrix, the sun direction into the light matrix (D_001F5880), the fog near distance and fog/clear colours |
| 2026-12-10 | `00119DF0` | `func_00119DF0` - -> `Ring_UpdateAccessoryFlags` 2 | Clears game_work_state.mode_flags and sets one bit per accessory ring id in equipped_rings[5..9]; the bits are read by the ring charge speed (0x100), the game clock (0x200) and the level-up code (0x400) |
| 2026-12-10 | `00119458` | `func_00119458` - -> `Stage_SelectTextureTable` 2 | Uploads memory_arena tex_table (argument 1) or alt_tex_table (otherwise) with Texture_UploadTableAll, stores the VRAM texture pages and records which one is active in game_work_state; called from the script camera opcode |
| 2026-12-10 | `001197B8` | `func_001197B8` - -> `Stage_CullModelsByArea` 2 | When game_work_state.cur_area changes, sets model flag 0x20 (the culled flag actor_culling.c tests) on every stage model whose spawn record area is neither the current area nor in the current area 0xFF-terminated visible list, and clears it on the others |
| 2026-12-10 | `00116298` | `func_00116298` - -> `GsVram_ShiftUp` 3 | Stores the top shift_y rows of a VRAM area to the scratchpad, copies the rest up by shift_y with the GS local-to-local copy and loads the saved rows back at the bottom, as gs_vram_shift_down/right do for the other directions |
| 2026-12-10 | `00116140` | `func_00116140` - -> `GsVram_CopyRect` 3 | Builds a BITBLTBUF/TRXPOS/TRXREG/TRXDIR=2 A+D GIF packet from its source and destination rectangle arguments (transmission from the top left), sends it and waits for the GIF |
| 2026-12-10 | `00115CE8` | `func_00115CE8` - -> `GsVram_CopyRectReverse` 3 | Same GS local-to-local copy packet as GsVram_CopyRect but with TRXPOS direction 3 (from the lower right), used by gs_vram_shift_down/right for overlapping copies |
| 2026-12-10 | `00117418` | `func_00117418` - -> `Stage_BeginPlay` 2 | Called by main after the stage load: points stage_control and the stage slot globals at the arrays memory_arena laid out, starts the script VMs on the stage script, places the camera at the saved camera anchor, links each model to its linked model and restores the saved prop and actor placements |
| 2026-12-10 | `00118FF8` | `func_00118FF8` - -> `Stage_LoadLightAndFog` 2 | Called by Stage_BeginPlay: builds the four GS clear RGBAQ words and the colour matrix rows from the stage header, keeps the base light and colour matrices for the time-of-day blend, loads the light matrix rows and saves the clear colour, fog vector and fog colour that ScriptOp_RestoreStageColors restores. |
| 2026-12-10 | `001014F8` | `func_001014F8` - -> `GamePad_Update` 3 | Each frame reads the pad mode, requests analog or pressure mode as the pressure option wants, copies the pad report (zeroed when no pad) and counts down the rumble |
| 2026-12-10 | `001032D8` | `func_001032D8` - -> `McSave_RunUnformatLoop` 2 | Shows the memory card screen and steps McSave_UpdateUnformat every frame (pad poll, sound, GS sync, frame counter in mc_save_work) until it returns -1 |
| 2026-12-10 | `00101A58` | `func_00101A58` - -> `RingMenu_Run` 2 | main calls it to open the ring menu (mode 0 or 1); it runs RingMenu_Init then frames of RingMenu_Update until that returns -1 or -2, saving and restoring the display frame buffer pages around it |
| 2026-12-10 | `00100C30` | `func_00100C30` - -> `GameLoop_BeginFrame` 1 | main calls it once per frame: it clears the per-frame hit and damage fields of every active actor, counts down the status and aura timers unless the clock is paused, and recomputes elem_power (70 percent while status 3 lasts) |
| 2026-12-10 | `0010C790` | `func_0010C790` - -> `ModelPacket_BindBoneMatrices` 2 | writes each part bone matrix (the zero matrix for hidden parts) into the matrix words of the model near-LOD draw packet; tex_ops_b_select_lod_packet calls it before returning omd_packet_end |
| 2026-12-10 | `0010C970` | `func_0010C970` - -> `ModelPacket_BindSubBoneMatrices` 2 | writes each part bone matrix (the zero matrix for hidden parts) into the matrix words of the sub packet; tex_ops_b_select_lod_packet calls it before returning sub_packet_end |
| 2026-12-10 | `0010CA48` | `func_0010CA48` - -> `ModelPacket_BindAltBoneMatrices` 2 | writes each part bone matrix into the matrix words of the model alt packet (alt_packet_end, alt omd slots) |
| 2026-12-10 | `0010C8C0` | `func_0010C8C0` - -> `ModelPacket_BindLinkedBoneMatrices` 2 | writes each own part bone matrix into the matrix words of the linked model draw packet |
| 2026-12-10 | `00110748` | `func_00110748` - -> `GsState_SetAlpha` 3 | sends an A+D packet that clears PABE and writes ALPHA_1 or ALPHA_2 (by the context argument) from the A, B, C, D and FIX fields |
| 2026-12-10 | `001107F8` | `func_001107F8` - -> `GsState_SetTest` 3 | sends an A+D packet writing TEST_1 or TEST_2 (by the context argument) from the eight TEST fields |
| 2026-12-10 | `001108B8` | `func_001108B8` - -> `GsState_SetZbuf` 3 | sends an A+D packet writing ZBUF_1 or ZBUF_2 (by the context argument) from zbp, psm and zmsk |
| 2026-12-10 | `00110A50` | `func_00110A50` - -> `GsState_SetTex1` 3 | sends an A+D packet writing TEX1_1 or TEX1_2 (by the context argument) from the seven TEX1 fields |
| 2026-12-10 | `00110B00` | `func_00110B00` - -> `GsState_SetTex2` 3 | sends an A+D packet writing TEX2_1 or TEX2_2 (by the context argument) from the six TEX2 fields |
| 2026-12-10 | `0010F768` | `func_0010F768` - -> `Vram_BackupFrame` 2 | copies the 640x224 frame the GS draws into (page 0x8C0 or 0 by context1_buffer_half) to the spare area at 0x1180 in 64x32 blocks through func_00115CE8 |
| 2026-12-10 | `0010F898` | `func_0010F898` - -> `Vram_RestoreFrame` 2 | copies the spare area at 0x1180 back to the frame the GS draws into (0x8C0 or 0 by context1_buffer_half), the reverse of Vram_BackupFrame |
| 2026-12-10 | `0010E550` | `func_0010E550` - -> `Screen_DrawLetterbox` 3 | draws two black untextured sprites across the screen width, top lines from the screen top and bottom lines up from the screen bottom |
| 2026-12-10 | `0010FF30` | `func_0010FF30` - -> `ModelCull_Test` 2 | returns 1 when the model is beyond the per-axis cull distance (setting flag 2), too deep in view space, off screen for its distance band, or beyond the squared cull distance |
| 2026-12-10 | `00110198` | `func_00110198` - -> `ModelCull_TestWide` 2 | the ModelCull_Test checks with a wider mid-distance band (2400 instead of 1800) and screen margins |
| 2026-12-10 | `00110418` | `func_00110418` - -> `ModelCull_TestSmall` 2 | for models of radius under 200 only: returns 1 when off screen or too deep beyond 1200 units, and sets flag 0x80 beyond 3600 |
| 2026-12-10 | `0010CE20` | `func_0010CE20` - -> `LightMatrix_Build` 2 | light and colour matrices for a model: tinted toward ModelInstance.point_light when flags bit 3, flashed by flash_timer/32, else LightMatrix_BuildScaled body; the model draw paths pass the results to the VIF light packet |
| 2026-12-10 | `0010EC20` | `func_0010EC20` - -> `Particle_DrawAll` 2 | collects the active particles of memory_work_buf_primary into a list, then draws them in passes: model particles with flag 0x10, plain models, sprites (flag 0x20, func_00108798), additive models (flag 4) after GsState_SetAlpha; clears particles whose timer ran out |
| 2026-12-10 | `0011C620` | `func_0011C620` - -> `Player_FallToFloor` 2 | moves player_render_work.eye_height_offset down to floor_height with a fall_frames-squared speed, plays the landing sounds and adds fall damage after more than 16 frames |
| 2026-12-10 | `0011C7A0` | `func_0011C7A0` - -> `Player_ClimbToFloor` 2 | the mirror of Player_FallToFloor: raises eye_height_offset up to floor_height with a climb_frames-squared speed, no sound or damage |
| 2026-12-10 | `0011C3A8` | `func_0011C3A8` - -> `Player_StepWalkCycle` 2 | advances player_render_work.walk_phase modulo 40 while moving, sets the Walk option bob height from it, and every fourth cycle with mode flag 0x800 calls Player_GainExp(1, 1) |
| 2026-12-10 | `00107A60` | `func_00107A60` - -> `Bone_TransformChildren` 3 | multiplies the matrix of each child of the bone (child, then the sibling chain) by the bone matrix on VU0; callers run it over every bone of a model |
| 2026-12-10 | `001091B8` | `func_001091B8` - -> `GifPrim_DrawWorldLine` 3 | projects two world points through world_view_matrix and sends a GIF line primitive (PRIM 1) with a colour per end and a depth bias added to z |
| 2026-12-10 | `001082A0` | `func_001082A0` - -> `ModelPacket_SendToVu1` 2 | builds a VIF1 DMA chain that unpacks world_view_matrix, a light and a colour matrix and the fog terms into VU1 memory and calls the given packet, binds the model bone matrices into its packet, then starts VIF1 DMA |
| 2026-12-10 | `00107F50` | `func_00107F50` - -> `ModelPacket_SendToVu1WithVectors` 2 | the ModelPacket_SendToVu1 chain with the caller view matrix, two more vectors unpacked at VU1 0x40 and 0x41 and the stage fog vector by reference |
| 2026-12-14 | `001BCE20` | `func_001BCE20` - -> `Script_StartVm` 3 | Takes the first VM with no script, sets its target and script id, walks the code to the 0x190 label whose operand is the id and clears its 16 commands; returns the VM index (callers start stage and model scripts with it). |
| 2026-12-14 | `001BD158` | `func_001BD158` - -> `Script_RunVmCommands` 3 | Calls every non-paused command of a VM (opcode without bit 0x8000) through the three opcode handler tables and returns how many commands are active. |
| 2026-12-14 | `001BDEE8` | `func_001BDEE8` - -> `Script_IssueCommand` 3 | Reads a command word (opcode high half, operand count low half), takes a free command slot, reads the operands into it and clears its step and state; the step loop calls it for every opcode it does not handle itself. |
| 2026-12-14 | `001BE250` | `func_001BE250` - -> `ScriptOp_StopAllVms` 3 | Command handler (clears its own opcode) that clears the script id and every command opcode of all 24 VMs. |
| 2026-12-14 | `001BB2C8` | `func_001BB2C8` - -> `Damage_CalcAgainstActor` 2 | menu_spell_apply_actor_damage calls it after filling the attacker and actor target records; it sums the attack powers against the target stats (time-of-day element bonus) into craft_preview_result.damage and rolls the status effects into the target status timers. |
| 2026-12-14 | `001BB750` | `func_001BB750` - -> `Damage_CalcAgainstPlayer` 2 | menu_spell_apply_player_damage calls it after filling the player target record; the same damage sum as Damage_CalcAgainstActor with the player aura timers (no damage, element 6 ignored, no status) and a minimum of 1. |
| 2026-12-14 | `001BB030` | `func_001BB030` - -> `Player_UpdateElemPower` 2 | Recomputes game_work_state.elem_power from elem_levels plus Ring_GetElemBonus of each equipped ring and Accessory_GetElemBonus of the equipped accessory, then copies it to unk_90 and sets ring_seen_bits for each owned ring; Player_InitStats calls it. |
| 2026-12-14 | `001BBC00` | `func_001BBC00` - -> `Spell_CalcHealPower` 3 | HealSpell_Update and HealWaveSpell_Update pass the player stats and the spell element powers; returns the summed scaled positive powers / 0x1000 |
| 2026-12-14 | `001BFAC8` | `func_001BFAC8` - -> `ScriptOp_TurnViewToPoint` 3 | script command handler: copies the operand point into the scripted camera path look_at target with a turn acceleration, ends when the view faces the point, stalls, or after 2400 frames |
| 2026-12-14 | `00120B30` | `func_00120B30` - -> `Actor_FallToFloor` 2 | Moves the actor model down toward ActorCtrl.floor_height with a speed growing with the square of the fall frame count (clamped to 4..32) and clears the falling flag on landing, like Player_FallToFloor does for the player |
| 2026-12-14 | `00120BE0` | `func_00120BE0` - -> `Actor_ClimbToFloor` 2 | Twin of Actor_FallToFloor that moves the actor up to ActorCtrl.floor_height (speed n*n/8+1, at most 8) and sets the climbing flag, like Player_ClimbToFloor |
| 2026-12-14 | `00120DA0` | `func_00120DA0` - -> `Actor_TestTaggedBonesHitPlayer` 2 | Walks the 32 bone tags of the actor data and, for each tag of the given kind, tests every marker point of that bone against the player cylinder (core_w45_d_point_cylinder); returns 1 on the first hit, 0 at the 0xFF end tag |
| 2026-12-14 | `00127840` | `func_00127840` - -> `Texture_LoadAltTableTm2` 3 | Loads the TM2 image at the 1-based index of the alternate stage texture table (memory_arena->alt_tex_table) through Texture_LoadTm2. |
| 2026-12-14 | `00126A78` | `func_00126A78` - -> `Stage_SlideAndWrapModels` 2 | Moves 16 stage models 8 units along -z each frame, wrapping them from -1700 back to 3000 and tilting them past -1400; with the flag at 0x20006B set it holds them at their spawn z instead. |
| 2026-12-14 | `0012AA70` | `func_0012AA70` - -> `Item_Use` 3 | the main loop calls it with item_use_request.item_id and the active item; it takes one of the item stock and applies the effect of the item use kind (HP, MP, ailment cures, element experience) |
| 2026-12-14 | `0011B9D0` | `func_0011B9D0` - -> `Player_YawStepToward` 3 | Returns the turn from angle towards the ground-plane heading from one point to another (Vec_AngleXZ), wrapped into -PI..PI and clamped to plus or minus max_step. |
| 2026-12-14 | `0011BAB0` | `func_0011BAB0` - -> `Player_PitchStepToward` 3 | Returns the turn from angle towards the pitch from one point to another (Vec_AnglePitch), wrapped into -PI..PI and clamped to plus or minus max_step. |
| 2026-12-14 | `0011CB58` | `func_0011CB58` - -> `Player_StepDeathCamera` 2 | Forces the hp to 0, lowers the eye height every frame, swings the camera pitch towards HALF_PI and rebuilds the view matrices; the per-frame player update runs it in place of the controls. |
| 2026-12-14 | `00177098` | `func_00177098` - -> `MenuParticle_DrawAll` 2 | Walks the 0x800-entry menu particle pool, projects each active particle and writes its colour and screen position into a GIF point packet, retiring particles whose timer reached zero |
| 2026-12-14 | `0016A808` | `func_0016A808` - -> `StatusPanel_DrawElementPowers` 2 | Prints each of the seven element names with its game_work_state.elem_power value and, when asked to preview, the ring_menu_buffer value with an arrow in colour 5 (higher) or 6 (lower). |
| 2026-12-14 | `001746C0` | `func_001746C0` - -> `ControllerMenu_Update` 3 | Draws the Controller Configuration screen: shows the button_config option name with left/right arrows, steps game_work_state.button_config with the pad and returns to the ring menu on cancel. |
| 2026-12-14 | `001686A8` | `func_001686A8` - -> `MenuBar_DrawStyled` 2 | Draws a bar from three sprites (left cap, a middle stretched to width, right cap) with texture 4, 0x27 or 0x28 by style; the menu screens draw their option and title boxes with it. |
| 2026-12-14 | `0016AFB8` | `func_0016AFB8` - -> `McSave_DrawAccessIcon` 2 | callers: drawn every frame of the memory card unformat loop of the title sequence and on the save data screen; body: a turning four-corner diamond (sinf/cosf of four quarter angles) above a pulsing bar |
| 2026-12-14 | `00163E50` | `func_00163E50` - -> `Sound_StepBgmSlot` 2 | body: stops the playing BGM sequence and starts another slot: mode 1 steps the four slots by step (wrapping), mode 2 toggles its two slots, mode 0 restarts the current one |
| 2026-12-14 | `00169FC8` | `func_00169FC8` - -> `StatusPanel_DrawClock` 2 | Prints the stage name, turns a sprite by the game hour, picks one of six time-of-day icons, pulses a bar and prints the day count with its ordinal suffix; the status screens call it at the top right. |
| 2026-12-14 | `00122B68` | `func_00122B68` - -> `Collision_TestSphereTriangle` 3 | Clears the scratchpad hit flag, takes the plane distance of a centre point to a triangle and stops when it is not under the radius, then tests the foot point with barycentric weights and else the three edges as capsules (core_w45_h_test_point_capsule with the squared radius); writes hit, distance and contact point to the collision result |
| 2026-12-14 | `00123708` | `func_00123708` - -> `Collision_TestRayTriangle` 3 | Clears the scratchpad hit flag, returns when the direction is parallel to the triangle plane, takes the distance along the direction to the plane and rejects it below zero or beyond the given maximum, then tests the hit point with barycentric weights on the dominant-axis plane; writes hit, distance and point to the collision result |
| 2026-12-14 | `00123DF8` | `func_00123DF8` - -> `Collision_TestSegmentCylinder` 3 | Tests the segment from an origin along a unit direction for a length against an upright cylinder (base point, radius, height): rejects it by height and reach, projects the cylinder axis onto the horizontal path, and writes hit, the distance along the segment to the cylinder wall and the contact point to the collision result; the dive attack of collision_w47_h tests its path against the player cylinder |
| 2026-12-14 | `00124BE8` | `func_00124BE8` - -> `Player_UpdateItemPickup` 2 | Called each frame from main while the pickup view runs (started by the action button on an item target without a script): holds the targeted item or drop in front of the camera turned towards it and shows its name; a second press pulls it in, and once it arrives it is added to the stock, removed from the stage and the function returns 1. |
| 2026-12-14 | `00103598` | `func_00103598` - -> `Model_ParseTp2` 2 | Model_LoadTp2File hands it the TP2 file after its read check; it binds the part list (part definitions, strips, vertices, normals) and returns the end of the data. |
| 2026-12-14 | `001036D0` | `func_001036D0` - -> `Model_ParseTp2ToArena` 2 | Same TP2 part-list walk as Model_ParseTp2, but always allocates the part nodes from the arena pointer its caller passes and always copies the rest pose. |
| 2026-12-14 | `00103CD8` | `func_00103CD8` - -> `Model_ParseOp2` 2 | Model_LoadOp2File hands it the OP2 file after its read check; it binds the TP2-style part list, then the OP2 links (op2_extra) and sets render flag 0x4000. |
| 2026-12-14 | `00100F70` | `func_00100F70` - -> `Display_Init` 2 | Called once from main at boot: sets up both GS double buffers (sceGsSetDefDBuff, 640x224, the second retargeted to the context 2 registers), the two view-screen matrices and uploads the VU1 microprograms. |
| 2026-12-14 | `001040C8` | `func_001040C8` - -> `Debug_ViewFramePages` 2 | Prints the page it shows (tbp:%d) while up and down step the frame buffer page of both display environments by 8; circle ends it and restores the 640-wide double buffer and the original pages. |
| 2026-12-14 | `0015B180` | `func_0015B180` - -> `Particle_InitRingBurst` 2 | Sets up the ring-burst work that Particle_UpdateRingBurst reads each frame: the pitch from rot[0], the radius and its growth over the duration, and the colour step per frame. |
| 2026-12-14 | `0015B250` | `func_0015B250` - -> `Particle_UpdateRingBurst` 2 | Per-frame update of the ring-burst particle that Particle_InitRingBurst sets up: grows the radius, steps the colour, faces the camera and spawns eight particles of its spawn_kind around the ring. |
| 2026-12-14 | `001BA920` | `func_001BA920` - -> `Player_PoisonWobble` 2 | Its only caller runs it while status_timers[0] (poison) is nonzero; it rolls the camera on a 128-frame cycle of that timer, takes 2 HP at each peak and tints the screen |
| 2026-12-14 | `001038F8` | `func_001038F8` - -> `Model_ParseOmd` 3 | Model_LoadOmdFile hands it the OMD file buffer; it reads the part count from the OMD header, binds the slot and part definition arrays, builds the bone matrices and returns the end of the file. |
| 2026-12-14 | `00103A28` | `func_00103A28` - -> `Model_ParseOmdKeepPartDefs` 3 | Same OMD header walk as Model_ParseOmd but it skips the file part definitions and builds the bones from the part definitions the model already has. |
| 2026-12-14 | `00131930` | `func_00131930` - -> `Actor_InitCtrl` 3 | binds the controller to its model, resets the bone animation state, clears the handlers and queues the entity id start step |
| 2026-12-14 | `0015C0E0` | `func_0015C0E0` - -> `Particle_UpdateDrop` 2 | update callback of particle kind 29 (Particle_InitDrop sets its velocity): falls by that velocity and, past the floor height, spawns spell 0x26 and a splash particle, then fades the colour |
| 2026-12-14 | `0015F408` | `func_0015F408` - -> `Particle_BurstVortex` 2 | vortex state 3 (D_00330928[3], kind 47, after Particle_LiftVortex sets it): spawns one or two flash particles in the palette of the vortex magic |
| 2026-12-14 | `00133A60` | `func_00133A60` - -> `WingFlyer_FlyStep` 2 | the step entity_act_f_init_wings queues: rests, then flies 400 units along a yaw toward the target or a random turn, easing over 60 frames, and flaps wing bones 20 to 23 |
| 2026-12-14 | `00137CE0` | `func_00137CE0` - -> `Sentinel_TurnAndHop` 2 | Queued by the sentinel idle and dash start with a target yaw; eases rot[1] to it with turn anims 10-13, then hops sideways (anims 8/9, alternating turn_side) and picks melee, beam or dash by the target band. |
| 2026-12-14 | `0011BB90` | `func_0011BB90` - -> `Player_StepFreeFlyCamera` 2 | Dead code (no caller or pointer): moves and turns the camera from the held pad buttons with eased step counters, can follow the scripted camera path, then builds the camera matrices like Player_StepDeathCamera. |
| 2026-12-14 | `00164CA0` | `func_00164CA0` - -> `Sound_StartSeVoice` 2 | Every sound effect play call fills se_voice_scratch_ptr and returns its result; maps the id through StageControl.se_map, takes a free se_voice_slots entry and keys the note with SoundDriver_NoteOn (returns the slot or an error code 0x50-0x54). |
| 2026-12-14 | `0016B6F0` | `func_0016B6F0` - -> `ListMenu_Update` 3 | Animates the open and close of one effect_config_menus list menu, draws its rows, and returns its event (8 on cancel, 0x100 + item on confirm, 0x200 + item on a cursor move). |
| 2026-12-14 | `001750F0` | `func_001750F0` - -> `ShopMenu_Run` 2 | Runs the gem shop screen state by state (lists the shop items, the gems owned, needed and selected, confirms the purchase); the load and save screens of the same unit are LoadMenu_Run and SaveMenu_Run. |
| 2026-12-14 | `001C9680` | `func_001C9680` - -> `DebugPage_TuneFog` 3 | The pad moves the debug cursor mask and adjusts the selected fog distances, colours and culling range before updating both clear buffers. |
| 2026-12-14 | `001BCF68` | `func_001BCF68` - -> `Script_FindFreeCommandSlot` 3 | Scans the VM command array for the first zero opcode and sets the overflow flag and returns slot zero when all sixteen are occupied. |
| 2026-12-14 | `001789C8` | `func_001789C8` - -> `MessageWindow_DrawFrame` 3 | MessageWindow_Update passes the opening height and style to this function, which draws three adjacent textured strips across the message window. |
| 2026-12-14 | `0017C738` | `func_0017C738` - -> `Spell_CheckHits` 3 | Runs the selected hit test against actors and the player, checks guards, applies damage and returns the combined hit flags. |
| 2026-12-14 | `00111660` | `Actor_SelectBestSlot` 1 -> `Spell_FindStrongestElement` 2 | Both guard callbacks pass the incoming spell and select the largest of its first seven attack powers, the seven elements used by the damage calculation. |
| 2026-12-14 | `00166A60` | `func_00166A60` - -> `RingMenu_GetCategory` 2 | RingMenu_BuildCategoryList assigns the result for each owned ring ID to the category field of its menu entry. |
| 2026-12-14 | `001A2BE0` | `func_001A2BE0` - -> `PillarSpell_SpawnBeam` 2 | PillarSpell_Burst calls this twice with opposing angles to aim a beam from below the spell to a point on its perimeter and spawn two glows there. |
| 2026-12-14 | `001689C0` | `func_001689C0` - -> `MenuText_DrawString` 3 | Scans the string for glyphs in the menu font table, handles spaces and the narrow spacing marker, and draws one textured rectangle per glyph. |
| 2026-12-14 | `00108518` | `func_00108518` - -> `GifPrim_DrawTexturedSprite` 3 | Builds a texture and palette packet for GS context 1, then emits two vertices with a common colour and a texture coordinate pair per vertex. |
| 2026-12-14 | `00108798` | `func_00108798` - -> `GifPrim_DrawTexturedSpriteContext2` 3 | Programs the context 2 texture and clamp registers before drawing the same two-vertex sprite as GifPrim_DrawTexturedSprite. |
| 2026-12-14 | `00108A18` | `func_00108A18` - -> `GifPrim_DrawSolidSprite` 2 | Sends two positions with one colour and no texture coordinates for the solid screen overlays in Sprite_DrawFullscreenOverlayBoth. |
| 2026-12-14 | `00108B40` | `func_00108B40` - -> `GifPrim_DrawTexturedQuad` 3 | Sends four coloured vertices and selects the horizontal and vertical texture coordinates by column and row. |
| 2026-12-14 | `00108E00` | `func_00108E00` - -> `GifPrim_DrawShadedTriangle` 3 | The packet contains three positions, each with its own colour and texture coordinates. |
| 2026-12-14 | `00109398` | `func_00109398` - -> `GifPrim_DrawNearestSprite` 2 | Writes zero to TEX1 so both filter fields select nearest sampling, then sends a two-vertex textured sprite. |
| 2026-12-14 | `00155CA8` | `func_00155CA8` - -> `Wyvern_Init` 2 | The wyvern entry handler queues this function to initialise the body chain, install callbacks and start the sweep step. |
| 2026-12-14 | `00156890` | `func_00156890` - -> `Wyvern_Update` 2 | Wyvern_Init installs it as on_update to aim the body chain, run the current action and update the tail and timers. |
| 2026-12-14 | `00157E40` | `func_00157E40` - -> `EnemyDebugMenu_EditBody` 3 | Edits HP, damage HP, radius and height through the debug menu and writes them back to the actor data and model. |
| 2026-12-14 | `00178700` | `func_00178700` - -> `Hud_DrawTexturedSprite` 2 | MessageWindow_DrawFrame and menu callers use this two-vertex textured draw with an optional texture setup packet. |
| 2026-12-14 | `0017F580` | `func_0017F580` - -> `SparkRingBurst_Update` 2 | The update table for spell kind 2 selects this one-frame effect, which emits two groups of rotating sparks followed by five ring sprites. |
| 2026-12-14 | `0017FE48` | `func_0017FE48` - -> `FanBolt_Update` 2 | FanSpell_Update emits kind 5 bolts and the kind 5 update moves each bolt, checks hits and spawns kind 6 at a struck actor. |
| 2026-12-14 | `001808E8` | `func_001808E8` - -> `OrbStormSpell_Update` 2 | The kind 7 update charges and emits 32 kind 8 orbs when its timer reaches 64. |
| 2026-12-14 | `00187BD8` | `func_00187BD8` - -> `ArcBurstSpell_Burst` 2 | ArcBurstSpell_Fly enters this state on expiry or impact to test hits, play the burst sound and emit sparks and rings. |
| 2026-12-14 | `001883E8` | `func_001883E8` - -> `MarkSpell_Fly` 2 | The state between MarkSpell_Charge and MarkSpell_Hold moves the spell, checks hits and marks the struck actor for 120 frames. |
| 2026-12-14 | `0018EF08` | `func_0018EF08` - -> `GroundTrailSpell_Move` 2 | The ground movement state checks hits and emits two trail particles with different palettes every five frames. |
| 2026-12-14 | `001893E0` | `func_001893E0` - -> `LobSpell_Impact` 2 | The lob spell enters this state on a floor hit, emitting twelve radial particles and sixteen more positioned from floor checks. |
| 2026-12-14 | `0018DA18` | `func_0018DA18` - -> `GroundBurstSpell_Update` 2 | The update table for kind 0x30 selects this ground-tracking spell, which tests hits and emits periodic bursts in groups of four and eight. |
| 2026-12-14 | `00179B30` | `func_00179B30` - -> `MessageWindow_DrawText` 2 | The message window calls this routine to interpret text, upload glyphs, choose colours and draw the cursor. |
| 2026-12-14 | `0018FC78` | `func_0018FC78` - -> `CameraFieldSpell_Update` 2 | The state table for kind 0x37 selects this camera-centred effect, which follows the eye position, checks hits and emits particles on a timer. |
| 2026-12-14 | `0019A4C0` | `func_0019A4C0` - -> `WaveSpell_Fly` 2 | This state of the wave spell moves its projectiles and tests the target before calling WaveSpell_OrbitPointPair. |
| 2026-12-14 | `0019A7E8` | `func_0019A7E8` - -> `WaveSpell_Gather` 2 | The wave spell's third state draws the orbiting pair closer to the target and emits bolts before advancing to state 3. |
| 2026-12-14 | `00178C60` | `func_00178C60` - -> `Hud_DrawStatusGauges` 3 | Draws the threat indicator and HP, MP and ring charge gauges, including the animated drop from the previous HP value. |
| 2026-12-14 | `00111780` | `Texture_LoadTm2` 0 -> `Texture_LoadTm2` 3 | Reads the image dimensions and pixel format from the TM2 header and uploads the image plus the matching 16 or 256 colour palette to GS memory. |
| 2026-12-14 | `0019F440` | `func_0019F440` - -> `TrackSpell_EmitOrbitSparks` 2 | The tracking spell update calls this routine to emit four rotating sparks whose orbit radius depends on the target distance. |
| 2026-12-14 | `001A47B0` | `func_001A47B0` - -> `VortexSpell_EmitSpinningPair` 2 | The vortex charge handler emits particles 0x91 and 0x92 with opposite rotations and a sine-scaled height. |
| 2026-12-14 | `00122580` | `func_00122580` - -> `Collision_FindPropFloors` 3 | Checks the prop positions against stage triangle groups and records the supporting model index for each landed prop. |
| 2026-12-14 | `00122FD8` | `func_00122FD8` - -> `Collision_TestCylinderTriangle` 3 | Tests an upright cylinder against a triangle plane and its three edges and writes the contact and unit normal to the collision result. |
| 2026-12-14 | `001AE7A0` | `func_001AE7A0` - -> `RankSpell_EncircleTarget` 2 | RankSpell_Fly enters this state on impact and the effect follows the target centre while spacing rings along its height. |
| 2026-12-14 | `0017AA60` | `func_0017AA60` - -> `Hud_DrawShadedTriangle` 3 | Emits a three-vertex GIF packet with a separate colour and position for each vertex. |
| 2026-12-14 | `0017AB90` | `func_0017AB90` - -> `Hud_DrawGrayRectangle` 3 | Converts position and dimensions to two screen vertices and sends a grey sprite at the requested alpha. |
| 2026-12-14 | `001220A0` | `func_001220A0` - -> `Collision_SetActorFloorHeights` 3 | The stage reset calls this after placing the player to set each active controller's floor height from the highest supporting floor or the actor's current height. |
| 2026-12-14 | `001139C8` | `func_001139C8` - -> `Model_CopyDrawPacket` 3 | Walks the model's mesh and strip packets, copies the resulting byte range into the alternate packet buffer and returns the next arena address. |
| 2026-12-14 | `001150C8` | `func_001150C8` - -> `Model_ApplyPointLight` 3 | Transforms the light into each mesh's coordinates, adds colour scaled by the squared distance inside the radius and restores the original vertex colour outside it. |
| 2026-12-14 | `001ACA68` | `func_001ACA68` - -> `BoundSpell_Fly` 2 | The bound spell checks hits in this movement state, enters the hold state on a damaging hit and takes state 3 on a blocked hit. |
| 2026-12-14 | `001B5C68` | `func_001B5C68` - -> `CrawlSpell_Move` 2 | The crawl spell calls this step to move along its rotation, probe the floor and distinguish ground contact from leaving the height range. |
| 2026-12-14 | `00166410` | `func_00166410` - -> `Texture_UploadUiPage` 3 | Reads a UI image header and uploads both its indexed pixels and its 16 by 16 palette, substituting default VRAM addresses for zero arguments. |
| 2026-12-14 | `00126250` | `func_00126250` - -> `Stage_InitOrbActorFlags` 2 | Sets the actor slot flags for the stage whose update hook controls the orb display, with a separate setting for slot 9. |
| 2026-12-14 | `00127868` | `func_00127868` - -> `Stage_UpdateOrbDisplay` 2 | The paired stage update hook finds the item model for each active orb, updates its transform and submits its draw packet. |
| 2026-12-14 | `00187150` | `func_00187150` - -> `ArcBurstSpell_Gather` 2 | The spell's orbiting glows converge on the target as it emits three arcs before entering the strike state. |
| 2026-12-14 | `0017E6A8` | `func_0017E6A8` - -> `HoldBoltSpell_Fly` 2 | The bolt's movement state marks the target after a hit and switches to the hold state. |
| 2026-12-14 | `00128A18` | `func_00128A18` - -> `Stage_DrawRippleOverlay` 2 | The stage draw table selects this hook to submit three overlapping quads with a sine-driven offset when the stage flag is set. |
| 2026-12-14 | `0012A320` | `func_0012A320` - -> `ItemDrop_ResetStage` 2 | The stage reset calls it to initialise dropped items and set model flags according to each item's kind and taken bit. |
| 2026-12-14 | `0017DA70` | `func_0017DA70` - -> `Spell_UpdateAll` 3 | Builds the active actor list used by Spell_CheckHits, dispatches each active spell by ID and deactivates slots when their timers expire. |
| 2026-12-14 | `001BA848` | `func_001BA848` - -> `Player_DrawDamageFlash` 3 | Draws a red fullscreen overlay with alpha derived from the damage timer, applies the camera kick and decrements the timer. |
| 2026-12-14 | `00166CD0` | `func_00166CD0` - -> `Menu_DrawScreenBorder` 3 | Draws four mirrored corner sprites and four connecting strips around the full 640 by 224 menu screen. |
| 2026-12-14 | `00167410` | `func_00167410` - -> `Menu_DrawPressureGauge` 2 | The options screen passes the saved pressure level to this function to draw a backing strip and one more segment than the zero-based level. |
| 2026-12-14 | `00119318` | `func_00119318` - -> `Stage_AllocateModelSlots` 3 | Carves model, prop, actor, item and linked model arrays from the supplied base and returns the address after the last array. |
| 2026-12-14 | `001BC318` | `func_001BC318` - -> `RingForge_RollFromTrios` 3 | The forge screen passes six orb slots and this routine rolls one magic kind from each group of three before choosing the ring ID. |
| 2026-12-14 | `001BC810` | `func_001BC810` - -> `RingForge_RollFromPool` 3 | The combine screen passes six orb slots and this routine draws twice from their combined weights and returns the resulting ring ID. |
| 2026-12-14 | `001198E8` | `func_001198E8` - -> `Stage_DrawActorShadows` 3 | Selects actor casters for each stage receiver, scales the shadow by floor height and sends the linked surface and caster to the model draw routine. |
| 2026-12-14 | `0011C858` | `func_0011C858` - -> `Player_StepWeaponModel` 3 | Animates and lights the equipped model, saves its two trail markers and tests the swing against actors during the active frames. |
| 2026-12-14 | `00168E28` | `func_00168E28` - -> `SoundMenu_DrawOutputChoices` 2 | The sound screen supplies the stereo and mono alpha levels to this pair of texture page 5 labels. |
| 2026-12-14 | `001694A0` | `func_001694A0` - -> `StatusPanel_DrawAttributes` 3 | Renders the health, magic, experience, equipped rings and element values on the player status screen. |
| 2026-12-14 | `0016DFF8` | `func_0016DFF8` - -> `StatusPanel_DrawElementRow` 3 | Draws seven stat badges and formats each supplied elemental power with its colour and signed value. |
| 2026-12-14 | `0013EBA8` | `func_0013EBA8` - -> `HoverFlyer_TrackTarget` 2 | HoverFlyer_Init schedules this handler to track the target height, sidestep according to yaw and attack when in range. |
| 2026-12-14 | `001427F0` | `func_001427F0` - -> `Stalker_ScaleTurnSpeed` 3 | Stalker_ChaseTarget uses it to scale the signed turn speed with a minimum magnitude converted from degrees. |
| 2026-12-14 | `00110588` | `func_00110588` - -> `GsState_SetStageDefaults` 2 | The stage setup routine calls it to set alpha and pixel tests for both contexts and to send the stage fog colour. |
| 2026-12-14 | `00110678` | `func_00110678` - -> `GsState_SetBlackFogDefaults` 3 | Sends alpha and test settings to both GS contexts and clears the FOGCOL register in the same packet. |
| 2026-12-14 | `0016C2D8` | `func_0016C2D8` - -> `StatusPanel_DrawEntryDetails` 3 | The four menu kinds select an icon, name and description, with a spell cost or magic level when applicable. |
| 2026-12-14 | `0016DA60` | `func_0016DA60` - -> `RingMenu_DrawRingDetails` 3 | Draws the ring name, indexed type label, MP cost and elemental values on the ring collection screen. |
| 2026-12-14 | `00115E48` | `gs_vram_shift_down` 0 -> `GsVram_ShiftDown` 3 | Saves the bottom rows in scratchpad memory, shifts the rectangle down and restores the rows at the top. |
| 2026-12-14 | `00115FE0` | `gs_vram_shift_right` 0 -> `GsVram_ShiftLeft` 3 | Saves the left columns, copies from source X equal to the shift to destination X zero and restores the saved columns at the right. |
| 2026-12-14 | `0016D7A8` | `func_0016D7A8` - -> `SoundMenu_DrawVolumeBar` 3 | The sound menu passes one of the two volume levels to scale the fill and select a frame for each slider. |
| 2026-12-14 | `00170D18` | `func_00170D18` - -> `RingMenu_UpdateCollection` 3 | The collection screen handles grid navigation and switches between ring entries and RingMenu_DrawRingDetails. |
| 2026-12-14 | `00119FE0` | `func_00119FE0` - -> `Player_UpdateControls` 3 | The main loop calls this once per active frame to interpret the pad, move the player and camera, select rings, cast spells and initiate swings. |
| 2026-12-14 | `0010E468` | `func_0010E468` - -> `Screen_DrawAfterimage` 2 | Alternates the two frame buffer texture bases by frame parity and draws a screen-sized sprite with half alpha. |
| 2026-12-14 | `0015F958` | `func_0015F958` - -> `Particle_GatherOrbGroups` 2 | The first orb phase moves the two groups of three slots toward separate points at a common descending height before changing phase. |
| 2026-12-14 | `0015FD28` | `func_0015FD28` - -> `Particle_MergeOrbGroups` 2 | The next orb phase gathers both groups at the centre and creates the coloured glow particles as they converge. |
| 2026-12-14 | `001418B8` | `func_001418B8` - -> `OrbStalker_StepTowardGoal` 3 | Steers toward a point offset along the target heading, avoids nearby peers inside the goal radius and selects the next handler by band. |
| 2026-12-14 | `001C4B40` | `func_001C4B40` - -> `McSave_BuildIconSys` 3 | Prepares the icon.sys header, title with save slot and level, lighting, colours and three filenames in the buffer passed to McSave_WriteFile. |
| 2026-12-14 | `00117630` | `func_00117630` - -> `Stage_DrawOpaqueModels` 2 | Draws the first pass of stage models, props, dropped items and actors, excluding the second pass flag and collecting the shadow receivers and casters. |
| 2026-12-14 | `00162D40` | `item_w44_c_find_active_part` 0 -> `Model_FindActivePart` 3 | The part cycle and tracking initialisers use this search for the first bone marked one, with 9999 indicating no active part. |
| 2026-12-14 | `00162D80` | `func_00162D80` - -> `Model_NumberParts` 3 | Tests the existing bone markers for a valid sequence and assigns the part indices when at least two markers are zero. |
| 2026-12-14 | `0015A6E0` | `func_0015A6E0` - -> `Particle_InitPartCycleFlipPitch` 2 | The kind 17 initialiser sets the part cycle timer, deactivates the particle if there is no active part and otherwise negates its pitch. |
| 2026-12-14 | `00159F58` | `func_00159F58` - -> `Particle_UpdateFlyFade` 3 | The kind 13 update advances the particle along its yaw and pitch and fades the colour toward the end of its lifetime. |
| 2026-12-14 | `0015AE00` | `func_0015AE00` - -> `Particle_UpdateFlyGrow` 3 | The kinds 20 and 21 update advances the particle along its heading, increases its scale, rolls it and fades the colour. |
| 2026-12-14 | `0016CAC0` | `func_0016CAC0` - -> `RingMenu_UpdateItemList` 3 | The ring and shop screens pass their item lists here for scrolling, drawing, changing quantities and handling confirmation or cancellation. |
| 2026-12-14 | `00117FC0` | `func_00117FC0` - -> `Stage_DrawTranslucentModelsAndOverlays` 3 | Draws the second model pass for flag 0x40, actor fades, particles, status effects, screen transitions and letterbox bars. |
| 2026-12-14 | `001627A0` | `func_001627A0` - -> `Particle_UpdateFloatEmber` 3 | The particle update table pairs this with the floating ember initialiser. It applies sinusoidal drift, accelerates the rise and fades the colour at both ends of the lifetime. |
| 2026-12-14 | `00112E18` | `func_00112E18` - -> `ModelAnim_BindStaticClip` 3 | The static animation pack loader calls this to relocate a clip and its child and sibling links into a fixed bone array and resolve the OP2 part links. |
| 2026-12-14 | `001BD790` | `func_001BD790` - -> `Script_EvalAssignment` 3 | Opcode 0x196 evaluates the terms of an integer or float expression and writes the result into one of three variable destinations. |
| 2026-12-14 | `001C8EE0` | `func_001C8EE0` - -> `DebugPage_RunMode` 3 | Dispatches the stage model walk and light or fog tuning pages by mode, switching the active tuning page on controller input. |
| 2026-12-14 | `0010FB18` | `func_0010FB18` - -> `ModelCull_AllVmdPointsOutside` 3 | Projects every point of the model VMD stream through the view matrix and returns true if each point falls outside a screen or depth limit. |
| 2026-12-14 | `001145F8` | `func_001145F8` - -> `ModelShadow_Draw` 3 | Builds the shadow view and part matrices and sends black strips with a fixed depth bias through the GIF packet buffers. |
| 2026-12-14 | `0010B188` | `func_0010B188` - -> `ModelShadow_ProjectOntoSurface` 3 | The stage shadow pass supplies a surface, a caster and a scale to project shadow texture coordinates onto nearby model strips and send their GIF packets. |
| 2026-12-14 | `001C1610` | `save_card_b_cd_seek_last` 0 -> `CdArchive_SeekSector` 3 | Sound_PlayStreamedChunk passes an absolute sector obtained from the voice file and the stream offset table, and this routine forwards it to sceCdSeek. |
| 2026-12-14 | `001C15D0` | `save_card_b_cd_seek_entry` 0 -> `CdArchive_SeekEntry` 3 | Adds the archive base and directory length to the indexed entry sector before calling sceCdSeek. |
| 2026-12-14 | `001636A0` | `item_w29_c_load_se_voice_bank` 0 -> `Sound_LoadEffectVoiceBank` 3 | The boot and audio reset paths read archive entry 2, upload its voice bank and retain the driver handle for sound effects. |
| 2026-12-14 | `001000C0` | `main` 0 -> `main` 3 | The SDK startup code calls this entry point, which boots the subsystems and runs the title, stage and menu loops. |
| 2026-12-14 | `001C8460` | `MovieStream_GetStamp` 0 -> `MovieStream_GetStamp` 3 | The MPEG timestamp callback asks this routine for the presentation and decode times of the queued region containing the current IPU read position. |
| 2026-12-14 | `00112638` | `tex_ops_a_bind_anim_guarded` 0 -> `ModelAnim_LoadMi2File` 3 | Reports an MI2 read failure and otherwise calls ModelAnim_BindClip with the supplied model and relocation flag. |
| 2026-12-14 | `00112CC8` | `tex_ops_a_bind_anim_pack_guarded` 0 -> `ModelAnim_LoadMixFile` 3 | Reports a MIX read failure and otherwise calls ModelAnim_BindPack with the supplied model and relocation flag. |
| 2026-12-14 | `001163F8` | `stage_debug_guard_log` 0 -> `Stage_CheckArrayFile` 2 | The file check is followed by the filename and ARRAY read error strings on failure, and the buffer is returned. |
| 2026-12-14 | `00103F68` | `func_00103F68` - -> `Model_SyncTextureBank` 3 | Compares the model bank flag against the slot upload selector, then adjusts every mapped strip's texture page and palette bases by the difference between the two VRAM banks. |
| 2026-12-14 | `00119670` | `func_00119670` - -> `Stage_InitModelFromSpawn` 3 | Copies a spawn record's transform, render flags, optional colour and packet vector into the model, builds its world transform and resets the fade and animation state. |
| 2026-12-14 | `00103EC8` | `func_00103EC8` - -> `Model_ParseHmd` 3 | Walks the HMD groups, relocates each vertex index into the collision scratchpad, records the vertex array and returns the next byte of the model file. |
| 2026-12-14 | `001245A8` | `func_001245A8` - -> `Player_FindInteractionTarget` 3 | Casts the view ray against actors and props and checks nearby stage items and drops, storing the interaction target and pickup index. |
| 2026-12-14 | `0016EBF8` | `func_0016EBF8` - -> `RingMenu_UpdateTrioForge` 3 | The first crafting screen chooses a ring, requires a gem in each group of three and passes the six slots to RingForge_RollFromTrios. |
| 2026-12-14 | `0016FD70` | `func_0016FD70` - -> `RingMenu_UpdatePoolForge` 3 | The second crafting screen accepts a gem in any slot and rolls the result with RingForge_RollFromPool. |
| 2026-12-14 | `0012C128` | `entity_w30_e_is_point_in_front` 0 -> `Actor_IsPointBehindXZ` 3 | Tests whether the XZ vector from the point to the actor has a positive dot product with the actor model Z axis. |
| 2026-12-14 | `0012C190` | `entity_w30_e_is_target_visible` 0 -> `Actor_CanPursueTarget` 2 | HomeReturn_WalkHome resumes strafing if the target lies within roaming bounds or the actor passes the anchor direction test. |
| 2026-12-14 | `0012C2E8` | `entity_w30_e_has_bone_state_in_range` 0 -> `Actor_HasTaggedBoneInFrameRange` 3 | Scans tagged sound entries for a valid bone with a frame timer in the inclusive range. |
| 2026-12-14 | `0012C3E8` | `entity_w30_e_spawn_aimed_spell_at_offset` 0 -> `Actor_SpawnSpellAtTargetOffset` 3 | Offsets the aim point using target yaw and height and converts the resulting direction to a spell rotation. |
| 2026-12-14 | `0012C500` | `entity_w30_e_spawn_spell_dir` 0 -> `Actor_SpawnSpellInDirection` 3 | Converts a supplied direction to wrapped angles and passes them to the same spell spawn as Actor_SpawnSpellAtTargetOffset. |
| 2026-12-14 | `0012C208` | `func_0012C208` - -> `Actor_AttackPlayer` 3 | Selects an actor attack, computes damage against the player, accumulates pending damage and plays the hit sound on a nonzero result. |
| 2026-12-14 | `00172390` | `func_00172390` - -> `RingMenu_UpdateAccessoryEquip` 3 | The ring menu calls this handler in state 15 to select an accessory, load the equipped model and update elemental power. |
| 2026-12-14 | `00154840` | `entity_caster_ensure_summon` 0 -> `Caster_EnsureSummon` 3 | Checks the linked spell and spawns a replacement from bone 11 if the active summon check fails. |
| 2026-12-14 | `00154898` | `entity_ai_reset_sub_timers` 0 -> `Actor_ClearLinkedCounters` 3 | Clears the two counters at indices five and six in the linked actor work record. |
| 2026-12-14 | `00154800` | `func_00154800` - -> `Caster_IsSummonActive` 3 | The caster checks the active flag, owner and spell definition 0xAE before deciding whether to spawn a replacement. |
| 2026-12-14 | `00116450` | `func_00116450` - -> `Stage_LoadFile` 3 | Reads the stage archive entry, binds model and animation data to spawn slots, installs script and texture tables, relocates the sound banks and returns the arena cursor. |
| 2026-12-14 | `00103160` | `func_00103160` - -> `CdArchive_RunLoadingScreen` 3 | Draws a black screen with the access icon and polls pads, sound and the archive read until last_completed becomes nonzero. |
| 2026-12-14 | `00167B20` | `func_00167B20` - -> `UiPanel_DrawFrame` 3 | Draws a shaded panel background followed by four mirrored corners and four edges using UI texture pages 0x14 to 0x16. |
| 2026-12-14 | `001683B0` | `func_001683B0` - -> `MenuBar_DrawShaded` 3 | Uses the requested shade on all three colour channels for two caps and a stretched centre, choosing the texture page by highlight state. |
| 2026-12-14 | `00175DD8` | `func_00175DD8` - -> `UiPanel_DrawFrameAtDepth` 3 | The save screens pass a depth for the corners and edges of this frame, which omits the background fill. |
| 2026-12-14 | `00113C30` | `func_00113C30` - -> `Model_FindFirstMarkerPosition` 3 | Finds the first red marker vertex in a model part and transforms its position by the corresponding bone matrix for effect and spell placement. |
| 2026-12-14 | `00113ED8` | `func_00113ED8` - -> `Model_FindMarkerPosition` 3 | The collision and player code supply a part and a skip count to select a marked strip and transform its vertex into world space. |
| 2026-12-14 | `0017ADC0` | `func_0017ADC0` - -> `Hud_DrawSolidRectangle` 3 | Unpacks an RGB colour, applies alpha and sends two corners of a flat GS sprite for the status panel selection row. |
| 2026-12-14 | `00113238` | `tex_ops_a_select_anim_slot` 0 -> `ModelAnim_SelectClip` 3 | Sets the active animation slot, clears its frame timer and resets every bone to the first keyframe. |
| 2026-12-14 | `001131C0` | `tex_ops_a_hermite_blend` 0 -> `ModelAnim_BlendHermite` 3 | Computes the cubic Hermite weights and calls Vector_WeightedSum4 on two keyframe vectors and their tangents. |
| 2026-12-14 | `00113288` | `tex_ops_c_is_anim_finished` 0 -> `ModelAnim_IsClipFinished` 3 | Compares the animation timer with the duration of the active clip. |
| 2026-12-14 | `0011F818` | `func_0011F818` - -> `Collision_MoveActors` 3 | Pushes apart actor and player cylinders, tests stage and prop triangles, and applies the resulting floor heights to falling and climbing actors. |
| 2026-12-14 | `00177858` | `func_00177858` - -> `Hud_DrawText` 3 | Draws ASCII or mapped double-byte glyphs with colour escapes and a small ASCII mode selected by control code 2. |
| 2026-12-14 | `00178028` | `func_00178028` - -> `Hud_DrawMessageText` 2 | HudMessage_Update calls this renderer for centred fading messages with additive blending and normal-width ASCII glyphs. |
| 2026-12-14 | `001768F0` | `func_001768F0` - -> `Sound_ComputeSpatialMix` 3 | Combines distance attenuation with camera-relative pan and a pitch bend beyond 80 degrees for the sound effect voice mixer. |
| 2026-12-14 | `00135740` | `model_combat_on_damage` 0 -> `Actor_ResolveWeaponPush` 3 | Uses the difference between two successive weapon endpoints to push a tracking actor and suppresses damage during the response. |
| 2026-12-14 | `00132890` | `entity_act_e_debug_enter_cam` 0 -> `ActorDebug_OnWeaponHit` 3 | After resynchronising peers the weapon hit handler queues ActorDebug_PlaceAtCamera. |
| 2026-12-14 | `00156A10` | `enemy_wyvern_check_hit_range` 0 -> `Wyvern_CheckWeaponRecoil` 3 | Queues recoil when the weapon hit point lies near bone 23 or 24. |
| 2026-12-14 | `00145EA8` | `map_w35_j_can_react_a` 0 -> `Guardian_CheckWeaponHit` 3 | The guardian weapon callback accepts a hit according to its idle animation test. |
| 2026-12-14 | `0013CC20` | `collision_w29_d_on_sight` 0 -> `Boss_PatrolOnWeaponHit` 3 | The installed weapon hit callback queues the boss patrol when the current step is idle. |
| 2026-12-14 | `0014FDF8` | `mapobj_behav_get_default_mode` 0 -> `MapObject_BlockWeaponDamage` 3 | The weapon callback returns two so Collision_CheckWeaponHits skips damage and still checks the hit effect. |
| 2026-12-14 | `0014EDF8` | `mapobj_flyer_check_aggro` 0 -> `Flyer_ReactToWeaponHit` 3 | An idle flyer hit by the weapon begins death for variant six or queues takeoff for the others. |
| 2026-12-14 | `001503C0` | `effect_beam_on_trigger_a` 0 -> `Beam_StartAttackOnWeaponHit` 3 | The weapon hit callback starts a beam attack and allows the damage calculation. |
| 2026-12-14 | `00120EF0` | `func_00120EF0` - -> `Collision_CheckWeaponHits` 3 | Player_StepWeaponModel calls this during a swing to test the weapon trail against actor cylinders, apply each target's hit response and calculate damage once per swing. |
| 2026-12-14 | `00121438` | `func_00121438` - -> `Collision_FindStageFloor` 3 | Tests a vertical drop against the selected stage side's hit meshes, writes the floor height and returns the strip kind plus one or zero for no hit. |
| 2026-12-14 | `001045E8` | `func_001045E8` - -> `Model_DrawLitStrips` 3 | Projects the model vertices, lights the normals, pairs each screen position with its indexed colour and sends the resulting untextured strips to the GS. |
| 2026-12-14 | `00109738` | `func_00109738` - -> `Model_DrawTexturedStrips` 3 | Projects visible model vertices and sends textured strips with a three-vertex clip history and a cached context-two TEX0 register. |
| 2026-12-14 | `00109B88` | `func_00109B88` - -> `Model_DrawOpaqueTexturedStrips` 3 | Sends the same textured strips as Model_DrawTexturedStrips with the alpha blending and fog bits cleared from the primitive. |
| 2026-12-14 | `0010C6C8` | `gfx_w29_h_project_vertices` 0 -> `Model_ProjectVertices` 3 | Projects batches of three vertices and a remainder through the VU0 screen projection helpers into SpriteVertex records. |
| 2026-12-14 | `0010C090` | `func_0010C090` - -> `ModelShadow_DrawSilhouette` 2 | Switches to the offscreen draw environment, projects the model using planar and bone transforms and emits dark untextured strips before restoring the screen. |
| 2026-12-14 | `0010AAA0` | `func_0010AAA0` - -> `Model_DrawSkyStrips` 3 | The stage draw passes its sky model to the billboard transform, then sets a fixed depth, applies the stage offset and fade, and sends textured strips. |
| 2026-12-14 | `0017A2E0` | `item_act_f_close_quick_item_bar` 0 -> `RingSelectBar_Hide` 3 | Clears the ring bar timer and copies the currently selected ring slot from game work. |
| 2026-12-14 | `001777F0` | `item_act_h_draw_text_fmt_d` 0 -> `Hud_DrawSmallTextWithAlpha` 3 | The format prefixes the text with the alpha control digit and the small font selector before Hud_DrawText renders it. |
| 2026-12-14 | `00177788` | `item_act_h_draw_text_fmt_c` 0 -> `Hud_DrawSmallTextWithColor` 3 | The format prefixes the text with a small font selector and a three-digit hexadecimal colour before Hud_DrawText renders it. |
| 2026-12-14 | `0017A300` | `func_0017A300` - -> `RingSelectBar_Draw` 3 | Centres the equipped ring name, draws the panel and five ring icons, pulses the selected icon and decrements the visibility timer. |
| 2026-12-14 | `00113460` | `func_00113460` - -> `ModelAnim_BlendToClip` 3 | Moves bone positions and rotations towards the first keyframe and selects the animation slot when the active tracks settle. |
| 2026-12-14 | `0017B000` | `func_0017B000` - -> `Hud_DrawTexturedQuad` 3 | Emits a textured quad with four STQ, RGBAQ and XYZ vertices, repeating one supplied colour at every corner. |
| 2026-12-14 | `0017B380` | `func_0017B380` - -> `Hud_DrawShadedTexturedQuad` 3 | Emits a textured quad using a distinct supplied colour at each corner in the same packet builder as Hud_DrawTexturedQuad. |
| 2026-12-14 | `001C6160` | `MovieDisplay_BuildFieldPackets` 0 -> `MovieDisplay_BuildFieldPackets` 3 | Builds the two GS field packets for a decoded movie picture, uploading its 16-by-16 macroblocks on the first field and selecting the sprite texture rectangle for each field. |
| 2026-12-14 | `00113688` | `func_00113688` - -> `ModelAnim_BlendToClipWithRotationLimits` 3 | Blends each active bone towards the first keyframe with lower and upper limits on each rotation step, selecting the clip once all six residuals meet their tolerances. |
| 2026-12-14 | `001817F8` | `effect_emit_f_orb_b_init` 0 -> `BeamEffect_Init` 3 | The kind 9 initialisation slot clears the faction and copies both beam endpoints from the particle parameter block. |
| 2026-12-14 | `0019B610` | `ring_act_aura_init` 0 -> `AuraSpell_Init` 3 | Starts a timed aura or takes over the previous active copy and refreshes the player aura timer. |
| 2026-12-14 | `0019B998` | `ring_act_aura_hold` 0 -> `AuraSpell_Hold` 3 | Holds this aura active by resetting the spell timer to two. |
| 2026-12-14 | `0019B9A8` | `ring_act_aura_noop` 0 -> `AuraSpell_DoNothing` 2 | The empty function at the end of the aura group returns immediately. |
| 2026-12-14 | `0012C360` | `func_0012C360` - -> `Actor_SpawnSpell` 3 | Uses the caster index and actor attack, resolves a spell definition by ID and stores that definition on the newly allocated spell. |
| 2026-12-14 | `00163368` | `func_00163368` - -> `ForgeOrb_SpawnLink` 3 | The forge orb gathering routines supply two positions and the function spawns a blue beam for a gap of at least 30 units. |
| 2026-12-14 | `00181838` | `func_00181838` - -> `BeamEffect_Update` 3 | The kind 9 update turns towards the saved beam endpoint and spawns one of four particle variants between the two points. |
| 2026-12-14 | `0019B808` | `func_0019B808` - -> `AuraSpell_SpawnGlow` 3 | The aura update passes an angle and opacity to place a glow around the player at a radius of 96 from the camera. |
| 2026-12-14 | `001A7000` | `func_001A7000` - -> `TargetSnareSpell_SpawnBeam` 3 | The snare effect supplies a start, rotation and target point to spawn a beam from palette nine when their separation reaches 50 units. |
| 2026-12-14 | `0018CA20` | `effect_w31_h_floor_spell_init` 0 -> `SpiralSpell_Init` 3 | The initialiser for the timed spiral places the spell at the floor below its probe and starts its 400-frame duration. |
| 2026-12-14 | `001AFB30` | `ring_w33_a_init_floor_spell` 0 -> `GroundSpiral_Init` 3 | The initialiser paired with the ground spiral update binds the target, probes for a floor and sets the initial duration to 400 frames. |
| 2026-12-14 | `0018CAD0` | `func_0018CAD0` - -> `SpiralSpell_Update` 3 | The spell update table pairs this routine with SpiralSpell_Init. It moves along the ground during the opening phase, tests hits and emits a pair of rising spirals every fourth frame. |
| 2026-12-14 | `001AFBE0` | `func_001AFBE0` - -> `GroundSpiral_Update` 3 | The handler paired with GroundSpiral_Init moves along the ground, stops the looping sound when movement ends and spawns rising spirals at the current position. |
| 2026-12-14 | `001B55E8` | `func_001B55E8` - -> `CrawlSpell_Update` 3 | Calls CrawlSpell_Move, tests for hits and emits timed particle groups according to the movement result and frame counter. |
| 2026-12-14 | `00114450` | `func_00114450` - -> `Model_FindPartBone` 3 | Maps the requested model part to the first matching bone in the active animation tracks, returning the part directly for unanimated or empty models and zero after an unsuccessful nonempty search. |
| 2026-12-14 | `001141D0` | `func_001141D0` - -> `Model_CountMarkerStrips` 3 | Counts strips with a red marker in raw model data or the draw packet. Actor_TestTaggedBonesHitPlayer uses the result as the bound for its marker queries. |
| 2026-12-14 | `00153910` | `entity_sentinel_spawn_wait` 0 -> `Sentinel_WaitForParent` 3 | Waits for the parent to become active before enabling the voice and entering the attack cycle. |
| 2026-12-14 | `001539A8` | `entity_sentinel_idle_or_attack` 0 -> `Sentinel_RunAttackCycle` 3 | Alternates a timed pursuit and braking phase before casting towards an offset from the target. |
| 2026-12-14 | `00153B08` | `entity_sentinel_pursue_action` 0 -> `Sentinel_PursueTarget` 3 | Steers in the target direction and cycles through the offset table while moving forward. |
| 2026-12-14 | `00153CC0` | `entity_sentinel_stop_move` 0 -> `Sentinel_Brake` 3 | Scales the velocity by the braking factor and applies it to the model. |
| 2026-12-14 | `00153CC8` | `entity_sentinel_nop` 0 -> `Sentinel_Idle` 3 | The empty motion callback is installed at initialisation before the pursuit starts. |
| 2026-12-14 | `00153CD0` | `entity_sentinel_update` 0 -> `Sentinel_Update` 3 | Increments the action timer, runs the active motion callback and clamps the model to the arena. |
| 2026-12-14 | `00153D10` | `entity_sentinel_check_owner_hit` 0 -> `Sentinel_CheckSpellOwner` 3 | Tests the spell owner against the parent and the matching controllers in its child list. |
| 2026-12-14 | `00153DA0` | `entity_sentinel_on_hit` 0 -> `Sentinel_RecoverFromHit` 3 | Adds vertical velocity while waiting to restart the attack cycle after a hit. |
| 2026-12-14 | `00153DF8` | `entity_sentinel_on_die` 0 -> `Sentinel_ShrinkOnDeath` 3 | Frees the voice and shrinks all three model axes until deactivation. |
| 2026-12-14 | `00153E88` | `entity_ai_set_sub_action` 0 -> `Sentinel_SetMotion` 3 | Sets the motion callback and resets its state and timer. |
| 2026-12-14 | `00153E98` | `entity_sentinel_advance_offset` 0 -> `Sentinel_AdvanceOffset` 3 | Wraps the index modulo four and copies both coordinates of the next offset to the controller. |
| 2026-12-14 | `00153910` | `Sentinel_WaitForParent` 3 -> `OrbChild_WaitForParent` 3 | Actor 0x30 checks for the orb parent 0x2E. Waits for the parent to become active before enabling the voice and entering the attack cycle. |
| 2026-12-14 | `001539A8` | `Sentinel_RunAttackCycle` 3 -> `OrbChild_RunAttackCycle` 3 | Actor 0x30 checks for the orb parent 0x2E. Alternates a timed pursuit and braking phase before casting towards an offset from the target. |
| 2026-12-14 | `00153B08` | `Sentinel_PursueTarget` 3 -> `OrbChild_PursueTarget` 3 | Actor 0x30 checks for the orb parent 0x2E. Steers in the target direction and cycles through the offset table while moving forward. |
| 2026-12-14 | `00153CC0` | `Sentinel_Brake` 3 -> `OrbChild_Brake` 3 | Actor 0x30 checks for the orb parent 0x2E. Scales the velocity by the braking factor and applies it to the model. |
| 2026-12-14 | `00153CC8` | `Sentinel_Idle` 3 -> `OrbChild_Idle` 3 | Actor 0x30 checks for the orb parent 0x2E. The empty motion callback is installed at initialisation before the pursuit starts. |
| 2026-12-14 | `00153CD0` | `Sentinel_Update` 3 -> `OrbChild_Update` 3 | Actor 0x30 checks for the orb parent 0x2E. Increments the action timer, runs the active motion callback and clamps the model to the arena. |
| 2026-12-14 | `00153D10` | `Sentinel_CheckSpellOwner` 3 -> `OrbChild_CheckSpellOwner` 3 | Actor 0x30 checks for the orb parent 0x2E. Tests the spell owner against the parent and the matching controllers in its child list. |
| 2026-12-14 | `00153DA0` | `Sentinel_RecoverFromHit` 3 -> `OrbChild_RecoverFromHit` 3 | Actor 0x30 checks for the orb parent 0x2E. Adds vertical velocity while waiting to restart the attack cycle after a hit. |
| 2026-12-14 | `00153DF8` | `Sentinel_ShrinkOnDeath` 3 -> `OrbChild_ShrinkOnDeath` 3 | Actor 0x30 checks for the orb parent 0x2E. Frees the voice and shrinks all three model axes until deactivation. |
| 2026-12-14 | `00153E88` | `Sentinel_SetMotion` 3 -> `OrbChild_SetMotion` 3 | Actor 0x30 checks for the orb parent 0x2E. Sets the motion callback and resets its state and timer. |
| 2026-12-14 | `00153E98` | `Sentinel_AdvanceOffset` 3 -> `OrbChild_AdvanceOffset` 3 | Actor 0x30 checks for the orb parent 0x2E. Wraps the index modulo four and copies both coordinates of the next offset to the controller. |
| 2026-12-14 | `00153798` | `func_00153798` - -> `OrbChild_Init` 3 | The start table entry for actor 0x30 chooses a cyclic offset, optionally places the model relative to its parent and installs the orb child motion, hit, guard and death callbacks. |
| 2026-12-14 | `001C2FC8` | `func_001C2FC8` - -> `McSave_CreateSlotDirectory` 3 | When the active slot has no directory it formats the numbered save path and returns the request status from sceMcMkdir. |
| 2026-12-14 | `0011CE58` | `game_loop_d_sync_actor_saved_camera` 0 -> `Actor_SetDistantTargets` 3 | Ring 0x2F redirects actors without flag 8 to the fixed far position, copying the position and camera rotation into each controller. |
| 2026-12-14 | `0011CEF8` | `game_loop_d_sync_actor_camera` 0 -> `Actor_RestoreCameraTargets` 3 | When the aura timer expires the frame tick calls this loop to point every active slot back at the camera position and rotation. |
| 2026-12-14 | `001144B8` | `tex_ops_c_calc_part_angles` 0 -> `Model_GetPartFacingAngles` 3 | Resolves the part to a bone, transforms a forward vector without translation, and writes pitch and yaw from the result. |
| 2026-12-14 | `0010E028` | `Vu0_ApplyMatrixNoTranslate` 0 -> `Vu0_ApplyMatrixNoTranslate` 3 | Copies the matrix to the scratchpad, zeroes the three translation components and applies the result to the input vector. |
| 2026-12-14 | `001316A8` | `entity_w49_c_init_controllers` 0 -> `Actor_InitStageControllers` 3 | Stage reset passes the controller and model arrays here to apply saved spawn flags, link parents and children, and dispatch the initial step of each enabled slot. |
| 2026-12-14 | `0013D068` | `collision_w29_d_sub_step_1` 0 -> `PatrolBoss_WaitForModeChange` 3 | The patrol update selects this handler in mode one. It installs the requested mode and resets both timers only when the request changes. |
| 2026-12-14 | `001929F0` | `player_w31_e_screen_flash_init` 0 -> `InvisibleSpell_Init` 3 | The Invisible ring selects spell 0x3F, whose initialiser sets its timer to 480 frames or 420 on a repeat cast. |
| 2026-12-14 | `00192AB0` | `ScreenFlashSpell_Update` 2 -> `InvisibleSpell_Update` 3 | The update entry for Invisible fades a camera flash according to the timer and spawns a screen sprite every 32 frames. |
| 2026-12-14 | `00192BB0` | `ScreenFlashSpell_SpawnSprite` 1 -> `InvisibleSpell_SpawnSprite` 3 | InvisibleSpell_Update calls this every 32 frames to spawn a screen sprite using palette colour four. |
| 2026-12-14 | `00198158` | `ring_spell_barrier_init` 0 -> `ProtectSpell_Init` 3 | The Protect ring selects spell 0x4F, whose initialiser sets its timer to 1800 frames or 1740 on a repeat cast. |
| 2026-12-14 | `00198218` | `func_00198218` - -> `ProtectSpell_Update` 3 | The update entry for Protect fades the camera flash and keeps the spell active until its timer runs out. |
| 2026-12-14 | `00198368` | `func_00198368` - -> `ProtectSpell_SpawnSprite` 3 | ProtectSpell_Update calls this on the offset 32-frame cycle to spawn a screen sprite with palette colour one. |
| 2026-12-14 | `001BFF20` | `script_op_clear_camera_offset` 0 -> `ScriptOp_ClearAuraTimers` 3 | Script opcode 0x8F clears the four player aura timers and then clears the command opcode. |
| 2026-12-14 | `001BE9C0` | `script_op_set_camera_params` 0 -> `ScriptOp_SetStageLayerAndCamera` 3 | Opcode 0x6C selects the texture table and active stage layer from its first argument, then sets camera position and two rotation components. |
| 2026-12-14 | `0019DD48` | `func_0019DD48` - -> `HoverOrbSpell_EmitSpirals` 3 | HoverOrbSpell_Land calls it during landing and it spawns type 0x29 and occasionally 0x2A at the orb position, both dispatched to spiral rise callbacks. |
| 2026-12-15 | `0011C518` | `core_w33_h_apply_platform_delta` 0 -> `Player_ApplyPlatformDelta` 3 | Player_UpdateControls calls it when the platform flag is set to add the model displacement to the camera and eye height and refresh the position anchor. |
| 2026-12-15 | `0011C598` | `core_w33_h_decay_camera_recoil` 0 -> `Player_DecayCameraRecoil` 3 | The recoil branch in Player_UpdateControls calls it to damp camera pitch and clear both recoil flags at the threshold or after 30 frames. |
| 2026-12-15 | `001C1E38` | `McSave_WatchPorts` 2 -> `McSave_WatchPorts` 3 | It polls each port, marks a type 2 card before the directory request, records space including 100 KB per matching entry and alternates ports after each scan. |
| 2026-12-15 | `001C20B0` | `McSave_RequestCardInfo` 0 -> `McSave_RequestCardInfo` 3 | It passes the current port and slot to sceMcGetInfo with the card type, free block and format fields as outputs. |
| 2026-12-15 | `0013CB60` | `collision_w29_d_update` 0 -> `PatrolBoss_UpdateMovement` 3 | It advances the movement timer, dispatches modes zero through two, updates head aim and steps the two masked animation channels. |
| 2026-12-15 | `0013C9A8` | `collision_w29_d_boss_patrol` 0 -> `PatrolBoss_Patrol` 3 | It requests the charge mode, selects strike or alert by distance band and queues idle after 600 frames without a transition. |
| 2026-12-15 | `0013D480` | `collision_w31_f_set_track_flag` 0 -> `PatrolBoss_RequestMode` 3 | It writes the requested movement mode that the three patrol boss mode steps compare with their own mode before switching. |
| 2026-12-15 | `0013D488` | `collision_w31_f_set_sub_mode` 0 -> `PatrolBoss_SetMode` 3 | It installs the active movement mode selected by PatrolBoss_UpdateMovement and resets the movement phase and timer. |
| 2026-12-15 | `0013CF78` | `PatrolBoss_Advance` 1 -> `PatrolBoss_Advance` 3 | PatrolBoss_UpdateMovement selects this for mode zero and it advances for up to 46 frames, waits for the channel animation to end and installs a requested mode. |
| 2026-12-15 | `00125CC0` | `gfx_hide_stage_prop_parts` 0 -> `Stage_EnableFirstActorEnvironmentMap` 3 | The stage 53 init hook sets the environment pass flag on every bone of actor slot zero, and the lit draw tests this flag before generating reflection coordinates and drawing a second pass. |
| 2026-12-15 | `00106230` | `func_00106230` - -> `Model_DrawProjectedStrips` 3 | It projects linked and unlinked OP2 vertices into the scratchpad and packs their textured strips into GIF chains with an explicit packet size check. |
| 2026-12-15 | `00109FD8` | `func_00109FD8` - -> `Model_DrawFoggedStrips` 3 | It projects model vertices with the fog terms and draws the textured strips with fog enabled and the supplied colour. |
| 2026-12-15 | `0010A530` | `func_0010A530` - -> `Model_DrawOpaqueFoggedStrips` 3 | It projects model vertices with fog and clears the blending bit for each textured strip before sending the GIF packet. |
| 2026-12-15 | `00104D48` | `func_00104D48` - -> `Model_DrawLitTexturedStrips` 3 | It lights the normals, combines each indexed colour and projected position with the strip texture coordinates, and sends GIF packets through scratchpad or main memory. |
| 2026-12-15 | `00106A38` | `func_00106A38` - -> `Model_DrawEnvironmentMappedStrips` 3 | It lights the model strips and uses reflected normals to draw a second texture pass on bones with environment mapping enabled. |
| 2026-12-15 | `0013FBB8` | `collision_act_b_sync_part_hp` 0 -> `BossPart_SyncStatusTimer` 3 | It copies the longer of two remaining durations into the shorter one at the same status index on both controllers. |
| 2026-12-15 | `0013FAC8` | `collision_act_b_boss_sync_parts` 0 -> `BossPart_SyncStatusEffects` 3 | For the linked 0x13 and 0x20 actors it synchronises five status timers and the spell marks, and resets the other target on event bit 4. |
| 2026-12-15 | `001320B8` | `entity_w43_j_dispatch_event` 0 -> `Actor_DispatchStatusEffects` 3 | The spell damage path passes the applied status bits here to reset the target on bit 4 and notify the registered controller callback. |
| 2026-12-15 | `0013C510` | `collision_w47_i_boss_init` 0 -> `PatrolBoss_Init` 3 | The start table points entity 0x0E here to install its movement and combat callbacks, configure the model and queue the idle action. |
| 2026-12-15 | `0013C658` | `script_behav_boss_idle` 0 -> `PatrolBoss_SelectIdleAction` 3 | It chooses the strike or alert action from the target band and requests advance when neither is selected. |
| 2026-12-15 | `0013C6D8` | `script_behav_boss_alert` 0 -> `PatrolBoss_SelectAlertAction` 3 | It requests charge movement and selects a strike, a continued alert animation or patrol according to the target band. |
| 2026-12-15 | `0013C750` | `collision_w42_i_boss_strike` 0 -> `PatrolBoss_Strike` 3 | It plays the close attack animation, checks target range and marks the first successful hit in the strike. |
| 2026-12-15 | `0013CA60` | `collision_w29_d_boss_attack` 0 -> `PatrolBoss_StartAttack` 3 | It plays the attack sound and animation before setting the active flag and queuing attack recovery. |
| 2026-12-15 | `0013CAE8` | `collision_w29_d_boss_attack_recover` 0 -> `PatrolBoss_RecoverFromAttack` 3 | It counts eleven recovery frames, clears the attack flag and queues the alert action. |
| 2026-12-15 | `0013CC68` | `collision_w29_d_on_alert` 0 -> `PatrolBoss_HandleAlert` 3 | The alert callback can restart recovery or queue an attack when the current step is alert and the band is at least two. |
| 2026-12-15 | `0013CCE8` | `collision_w29_d_check_guard` 0 -> `PatrolBoss_CheckGuard` 3 | The guard callback tests the attack flag and the direction of the incoming spell against the model forward vector. |
| 2026-12-15 | `0013CD68` | `collision_w29_d_on_hit` 0 -> `PatrolBoss_ReactToHit` 3 | The hit callback clears the attack flag, tests the push response and restores the saved position. |
| 2026-12-15 | `0013CDD0` | `collision_w29_d_on_damage` 0 -> `PatrolBoss_InterruptIdle` 3 | The damage callback cancels an active attack and switches the idle action to patrol with a sound. |
| 2026-12-15 | `0013D378` | `collision_w41_g_ease_bone_aim` 0 -> `PatrolBoss_UpdateHeadAim` 3 | It eases bone four toward the clamped target yaw except during the idle action. |
| 2026-12-15 | `0013D440` | `collision_w31_f_init_parts` 0 -> `PatrolBoss_SetPartChannels` 3 | It assigns the part flag and animation channel mask for the patrol model and its linked part. |
| 2026-12-15 | `0013D498` | `collision_w31_f_get_anim_channel` 0 -> `PatrolBoss_GetMovementAnimation` 3 | It reads the animation ID on channel one used by both movement animation selectors. |
| 2026-12-15 | `0013D4A8` | `collision_w31_f_is_channel_anim_finished` 0 -> `PatrolBoss_IsMovementAnimationFinished` 3 | It tests whether the model has finished the current channel one animation used by the movement and spin steps. |
| 2026-12-15 | `0013D4D0` | `collision_w42_d_play_channel_anim_a` 0 -> `PatrolBoss_PlayChargeAnimation` 3 | The charge step calls it to select animation eight, nine or ten from the current channel one animation and play it. |
| 2026-12-15 | `0013D550` | `collision_w42_d_play_channel_anim_b` 0 -> `PatrolBoss_PlayAdvanceAnimation` 3 | The advance step calls it to select animation zero, eleven or twelve from the current channel one animation and play it. |

## Functions

| address | name | certainty | evidence |
| --- | --- | ---: | --- |
| `001000C0` | main | 3 | The SDK startup code calls this entry point, which boots the subsystems and runs the title, stage and menu loops. |
| `00100C30` | GameLoop_BeginFrame | 1 | main calls it once per frame: it clears the per-frame hit and damage fields of every active actor, counts down the status and aura timers unless the clock is paused, and recomputes elem_power (70 percent while status 3 lasts) |
| `00100E00` | core_w44_b_init_stage_resources | 0 | inherited from the handover, not reviewed |
| `00100EC0` | System_GuardCheckStubA | 0 | inherited from the handover, not reviewed (handover note: returns 1 with 0x80-byte reserved stack pad) |
| `00100ED0` | System_GuardCheckStubB | 0 | inherited from the handover, not reviewed (handover note: returns 1 with 0x80-byte reserved stack pad) |
| `00100EE0` | Boot_InitHardware | 0 | inherited from the handover, not reviewed (handover note: boots IOP drivers, ERDATA.BIN, GS/DMA/VIF/VU/MC/SPU) |
| `00100F70` | Display_Init | 2 | Called once from main at boot: sets up both GS double buffers (sceGsSetDefDBuff, 640x224, the second retargeted to the context 2 registers), the two view-screen matrices and uploads the VU1 microprograms. |
| `00101160` | Memory_InitArenas | 0 | inherited from the handover, not reviewed (handover note: clears 21MB pool, configures main/mid/tail arenas) |
| `00101200` | Memory_ZeroWords | 0 | inherited from the handover, not reviewed (handover note: 32-bit word zero loop) |
| `00101238` | Memory_CopyWords | 0 | inherited from the handover, not reviewed (handover note: 32-bit word copy loop) |
| `00101270` | Memory_ResetArenas | 0 | inherited from the handover, not reviewed (handover note: recomputes MemoryArena cursors in D_001F6AF0) |
| `001012C8` | Memory_ConfigureArenas | 0 | inherited from the handover, not reviewed (handover note: optionally resets sizes and clears arenas) |
| `00101370` | Boot_InitIopAndModules | 0 | inherited from the handover, not reviewed (handover note: reboots IOP with IOPRP165.IMG and loads 9 IRX modules) |
| `001014A8` | GamePad_Init | 3 | Calls Pad_Init(0) and Pad_OpenPort(0, 0), sets pad_enabled and zeroes the game's pad report and button words. |
| `001014F8` | GamePad_Update | 3 | Each frame reads the pad mode, requests analog or pressure mode as the pressure option wants, copies the pad report (zeroed when no pad) and counts down the rumble |
| `001016B0` | Debug_ClearPadFlag | 0 | inherited from the handover, not reviewed (handover note: clears pad active flag) |
| `001016B8` | Debug_PrintVector4 | 0 | inherited from the handover, not reviewed (handover note: prints 4-component float vector via printf) |
| `00101740` | Boot_InitSubsystems | 0 | inherited from the handover, not reviewed (handover note: initializes arenas, sound/data subsystems, and loads common archive) |
| `001017B0` | Boot_LoadCommonArchive | 0 | inherited from the handover, not reviewed (handover note: loads archive 4 into buffer and binds common resource table pointers) |
| `00101898` | System_ClearWorkBuffers | 0 | inherited from the handover, not reviewed (handover note: clears game work buffers and resets 256 entity model slot texture states) |
| `00101A50` | System_UnusedStub | 0 | inherited from the handover, not reviewed (handover note: no-op system init stub) |
| `00101A58` | RingMenu_Run | 2 | main calls it to open the ring menu (mode 0 or 1); it runs RingMenu_Init then frames of RingMenu_Update until that returns -1 or -2, saving and restoring the display frame buffer pages around it |
| `00101C00` | core_w44_b_draw_menu_overlay | 0 | inherited from the handover, not reviewed |
| `00101CC0` | Vram_SaveTexturePages | 0 | inherited from the handover, not reviewed (handover note: stores GS VRAM pages 0x2640 and 0x3C40 to EE RAM) |
| `00101DC8` | Vram_RestoreTexturePages | 0 | inherited from the handover, not reviewed (handover note: restores GS VRAM pages 0x2640 and 0x3C40 from EE RAM) |
| `00101ED0` | Texture_PreloadArea | 0 | inherited from the handover, not reviewed (handover note: runs mode-1 preload texture pass on preloaded area) |
| `00103160` | CdArchive_RunLoadingScreen | 3 | Draws a black screen with the access icon and polls pads, sound and the archive read until last_completed becomes nonzero. |
| `001032D8` | McSave_RunUnformatLoop | 2 | Shows the memory card screen and steps McSave_UpdateUnformat every frame (pad poll, sound, GS sync, frame counter in mc_save_work) until it returns -1 |
| `001033F0` | Movie_PlayText0 | 0 | inherited from the handover, not reviewed (handover note: clears pad state, plays TEXT0.PSS, and uploads texture table) |
| `00103470` | Movie_PlayEndingStaff | 0 | inherited from the handover, not reviewed (handover note: plays TEXT1.PSS and STAFF.PSS ending sequence movies) |
| `00103510` | Movie_UnusedStub | 0 | inherited from the handover, not reviewed (handover note: no-op movie slot stub) |
| `00103518` | Model_LoadTp2File | 0 | inherited from the handover, not reviewed (handover note: guards and parses TP2 model geometry buffer into instance) |
| `00103598` | Model_ParseTp2 | 2 | Model_LoadTp2File hands it the TP2 file after its read check; it binds the part list (part definitions, strips, vertices, normals) and returns the end of the data. |
| `001036D0` | Model_ParseTp2ToArena | 2 | Same TP2 part-list walk as Model_ParseTp2, but always allocates the part nodes from the arena pointer its caller passes and always copies the rest pose. |
| `001037F8` | Model_AllocPartNodes | 0 | inherited from the handover, not reviewed (handover note: 16-byte aligns arena pointer and assigns part node array) |
| `00103848` | Model_ResetTransform | 0 | inherited from the handover, not reviewed (handover note: resets model position and rotation vectors to origin with w=1) |
| `00103878` | Model_LoadOmdFile | 0 | inherited from the handover, not reviewed (handover note: guards and parses OMD hierarchy/slot buffer into instance) |
| `001038F8` | Model_ParseOmd | 3 | Model_LoadOmdFile hands it the OMD file buffer; it reads the part count from the OMD header, binds the slot and part definition arrays, builds the bone matrices and returns the end of the file. |
| `00103A28` | Model_ParseOmdKeepPartDefs | 3 | Same OMD header walk as Model_ParseOmd but it skips the file part definitions and builds the bones from the part definitions the model already has. |
| `00103B50` | Model_BindSubOmd | 0 | inherited from the handover, not reviewed (handover note: binds secondary OMD slot table and packet bounds into model instance) |
| `00103BA0` | Model_LoadOmdHeaderOnlyFile | 0 | inherited from the handover, not reviewed (handover note: guards and binds OMD header/slot table into model instance) |
| `00103C20` | Model_BindOmdHeaderOnly | 0 | inherited from the handover, not reviewed (handover note: binds OMD slot table and part defs without copying transforms) |
| `00103C70` | Model_LoadOp2File | 0 | inherited from the handover, not reviewed (handover note: guards and parses OP2 geometry/extra table into model instance) |
| `00103CD8` | Model_ParseOp2 | 2 | Model_LoadOp2File hands it the OP2 file after its read check; it binds the TP2-style part list, then the OP2 links (op2_extra) and sets render flag 0x4000. |
| `00103DB8` | Model_LoadVmdFile | 0 | inherited from the handover, not reviewed (handover note: guards and binds VMD animation buffer into model instance) |
| `00103E30` | Model_ParseVmd | 0 | inherited from the handover, not reviewed (handover note: binds VMD entry count and pointer and returns end pointer) |
| `00103E50` | Model_LoadHmdFile | 0 | inherited from the handover, not reviewed (handover note: guards and parses HMD scratchpad group hierarchy into model instance) |
| `00103EC8` | Model_ParseHmd | 3 | Walks the HMD groups, relocates each vertex index into the collision scratchpad, records the vertex array and returns the next byte of the model file. |
| `00103F68` | Model_SyncTextureBank | 3 | Compares the model bank flag against the slot upload selector, then adjusts every mapped strip's texture page and palette bases by the difference between the two VRAM banks. |
| `001040C8` | Debug_ViewFramePages | 2 | Prints the page it shows (tbp:%d) while up and down step the frame buffer page of both display environments by 8; circle ends it and restores the 640-wide double buffer and the original pages. |
| `00104300` | Display_SwapMainBuffer | 0 | inherited from the handover, not reviewed (handover note: syncs vblank, sets half-offset, swaps context1 DBuff) |
| `00104378` | Display_SwapBuffers | 0 | inherited from the handover, not reviewed (handover note: swaps both GS display double buffers on vblank) |
| `00104478` | GifDma_SendSprChain | 0 | inherited from the handover, not reviewed (handover note: submits SPR source-chain DMA transfer on GIF channel 2) |
| `001044D8` | GifDma_SendNormal | 0 | inherited from the handover, not reviewed (handover note: submits normal SPR DMA transfer on GIF channel 2) |
| `00104548` | GifDma_SendChainWithTag | 0 | inherited from the handover, not reviewed (handover note: flushes cache and triggers tagged GIF DMA chain via D_0032EAE0) |
| `001045E8` | Model_DrawLitStrips | 3 | Projects the model vertices, lights the normals, pairs each screen position with its indexed colour and sends the resulting untextured strips to the GS. |
| `00104D48` | Model_DrawLitTexturedStrips | 3 | It lights the normals, combines each indexed colour and projected position with the strip texture coordinates, and sends GIF packets through scratchpad or main memory. |
| `00106230` | Model_DrawProjectedStrips | 3 | It projects linked and unlinked OP2 vertices into the scratchpad and packs their textured strips into GIF chains with an explicit packet size check. |
| `00106A38` | Model_DrawEnvironmentMappedStrips | 3 | It lights the model strips and uses reflected normals to draw a second texture pass on bones with environment mapping enabled. |
| `00107A60` | Bone_TransformChildren | 3 | multiplies the matrix of each child of the bone (child, then the sibling chain) by the bone matrix on VU0; callers run it over every bone of a model |
| `00107BE0` | game_loop_a_set_spr_gif_tag | 0 | inherited from the handover, not reviewed |
| `00107BF8` | game_loop_a_send_vif1_light_packet | 0 | inherited from the handover, not reviewed |
| `00107E48` | game_loop_a_send_vif1_matrix_packet | 0 | inherited from the handover, not reviewed |
| `00107F50` | ModelPacket_SendToVu1WithVectors | 2 | the ModelPacket_SendToVu1 chain with the caller view matrix, two more vectors unpacked at VU1 0x40 and 0x41 and the stage fog vector by reference |
| `001082A0` | ModelPacket_SendToVu1 | 2 | builds a VIF1 DMA chain that unpacks world_view_matrix, a light and a colour matrix and the fog terms into VU1 memory and calls the given packet, binds the model bone matrices into its packet, then starts VIF1 DMA |
| `00108508` | game_loop_a_noop_a | 0 | inherited from the handover, not reviewed |
| `00108510` | game_loop_a_noop_b | 0 | inherited from the handover, not reviewed |
| `00108518` | GifPrim_DrawTexturedSprite | 3 | Builds a texture and palette packet for GS context 1, then emits two vertices with a common colour and a texture coordinate pair per vertex. |
| `00108798` | GifPrim_DrawTexturedSpriteContext2 | 3 | Programs the context 2 texture and clamp registers before drawing the same two-vertex sprite as GifPrim_DrawTexturedSprite. |
| `00108A18` | GifPrim_DrawSolidSprite | 2 | Sends two positions with one colour and no texture coordinates for the solid screen overlays in Sprite_DrawFullscreenOverlayBoth. |
| `00108B40` | GifPrim_DrawTexturedQuad | 3 | Sends four coloured vertices and selects the horizontal and vertical texture coordinates by column and row. |
| `00108E00` | GifPrim_DrawShadedTriangle | 3 | The packet contains three positions, each with its own colour and texture coordinates. |
| `001091B8` | GifPrim_DrawWorldLine | 3 | projects two world points through world_view_matrix and sends a GIF line primitive (PRIM 1) with a colour per end and a depth bias added to z |
| `00109398` | GifPrim_DrawNearestSprite | 2 | Writes zero to TEX1 so both filter fields select nearest sampling, then sends a two-vertex textured sprite. |
| `00109610` | gfx_w28_h_send_vif1_part | 0 | inherited from the handover, not reviewed |
| `00109738` | Model_DrawTexturedStrips | 3 | Projects visible model vertices and sends textured strips with a three-vertex clip history and a cached context-two TEX0 register. |
| `00109B88` | Model_DrawOpaqueTexturedStrips | 3 | Sends the same textured strips as Model_DrawTexturedStrips with the alpha blending and fog bits cleared from the primitive. |
| `00109FD8` | Model_DrawFoggedStrips | 3 | It projects model vertices with the fog terms and draws the textured strips with fog enabled and the supplied colour. |
| `0010A530` | Model_DrawOpaqueFoggedStrips | 3 | It projects model vertices with fog and clears the blending bit for each textured strip before sending the GIF packet. |
| `0010AAA0` | Model_DrawSkyStrips | 3 | The stage draw passes its sky model to the billboard transform, then sets a fixed depth, applies the stage offset and fade, and sends textured strips. |
| `0010B188` | ModelShadow_ProjectOntoSurface | 3 | The stage shadow pass supplies a surface, a caster and a scale to project shadow texture coordinates onto nearby model strips and send their GIF packets. |
| `0010C090` | ModelShadow_DrawSilhouette | 2 | Switches to the offscreen draw environment, projects the model using planar and bone transforms and emits dark untextured strips before restoring the screen. |
| `0010C4C0` | DrawEnv_PutOffscreen | 0 | inherited from the handover, not reviewed (handover note: copies 128x128 offscreen source and sets 256x128 draw env) |
| `0010C630` | DrawEnv_PutScreen | 0 | inherited from the handover, not reviewed (handover note: restores active context1 draw environment) |
| `0010C6C8` | Model_ProjectVertices | 3 | Projects batches of three vertices and a remainder through the VU0 screen projection helpers into SpriteVertex records. |
| `0010C790` | ModelPacket_BindBoneMatrices | 2 | writes each part bone matrix (the zero matrix for hidden parts) into the matrix words of the model near-LOD draw packet; tex_ops_b_select_lod_packet calls it before returning omd_packet_end |
| `0010C8C0` | ModelPacket_BindLinkedBoneMatrices | 2 | writes each own part bone matrix into the matrix words of the linked model draw packet |
| `0010C970` | ModelPacket_BindSubBoneMatrices | 2 | writes each part bone matrix (the zero matrix for hidden parts) into the matrix words of the sub packet; tex_ops_b_select_lod_packet calls it before returning sub_packet_end |
| `0010CA48` | ModelPacket_BindAltBoneMatrices | 2 | writes each part bone matrix into the matrix words of the model alt packet (alt_packet_end, alt omd slots) |
| `0010CAF0` | ModelXform_BuildPartMatrix | 0 | inherited from the handover, not reviewed (handover note: builds articulated model part local matrix on scratchpad and appends transform) |
| `0010CBF8` | ModelXform_BuildInstanceMatrix | 0 | inherited from the handover, not reviewed (handover note: builds model instance world and view matrices on scratchpad) |
| `0010CD98` | LightMatrix_BuildScaled | 0 | inherited from the handover, not reviewed (handover note: copies and scales directional lighting matrices via sceVu0DivVectorXYZ) |
| `0010CE20` | LightMatrix_Build | 2 | light and colour matrices for a model: tinted toward ModelInstance.point_light when flags bit 3, flashed by flash_timer/32, else LightMatrix_BuildScaled body; the model draw paths pass the results to the VIF light packet |
| `0010D340` | ModelXform_BuildPlanarMatrix | 0 | inherited from the handover, not reviewed (handover note: builds planar X/Z-rotated shadow matrix projected onto XZ plane) |
| `0010D468` | ModelXform_BuildShadowViewMatrix | 0 | inherited from the handover, not reviewed (handover note: builds scaled world matrix and shadow-flattened view matrix) |
| `0010D5E8` | ModelXform_BuildXyzViewMatrix | 0 | inherited from the handover, not reviewed (handover note: builds XYZ Euler world matrix on scratchpad and view matrix) |
| `0010D770` | ModelXform_BuildZyxViewMatrix | 0 | inherited from the handover, not reviewed (handover note: builds ZYX Euler world matrix on scratchpad and view matrix) |
| `0010D8F8` | ModelXform_BuildWorldMatrixScaled | 0 | inherited from the handover, not reviewed (handover note: builds scaled world matrix for billboarded or Euler model instance) |
| `0010DB58` | ModelXform_BuildBillboardViewMatrix | 0 | inherited from the handover, not reviewed (handover note: builds camera-aligned billboard world and view matrices on scratchpad) |
| `0010DC60` | ModelXform_BuildSkyBillboardMatrix | 0 | inherited from the handover, not reviewed (handover note: builds sky dome billboard world and view matrices) |
| `0010DD88` | Matrix_BuildEulerZyx | 0 | inherited from the handover, not reviewed (handover note: constructs ZYX Euler rotation matrix from wrapped angles) |
| `0010DFD0` | Matrix_Multiply3x3 | 0 | inherited from the handover, not reviewed (handover note: multiplies upper 3x3 basis columns via VU0 macro instructions) |
| `0010E028` | Vu0_ApplyMatrixNoTranslate | 3 | Copies the matrix to the scratchpad, zeroes the three translation components and applies the result to the input vector. |
| `0010E078` | Backdrop_DrawSkyQuad | 0 | inherited from the handover, not reviewed (handover note: draws textured sky backdrop quad) |
| `0010E128` | Backdrop_DrawHorizonBand | 0 | inherited from the handover, not reviewed (handover note: draws scrolling three-segment horizon backdrop band) |
| `0010E248` | Backdrop_DrawDepthFogLayers | 0 | inherited from the handover, not reviewed (handover note: updates fog scroll state and draws 32 depth-layered fullscreen fog quads) |
| `0010E350` | Sprite_DrawFullscreenQuad | 0 | inherited from the handover, not reviewed (handover note: submits untextured fullscreen colored sprite quad) |
| `0010E3C0` | Sprite_DrawFullscreenOverlayBoth | 0 | inherited from the handover, not reviewed (handover note: submits fullscreen colored sprite overlay to both GS contexts) |
| `0010E468` | Screen_DrawAfterimage | 2 | Alternates the two frame buffer texture bases by frame parity and draws a screen-sized sprite with half alpha. |
| `0010E550` | Screen_DrawLetterbox | 3 | draws two black untextured sprites across the screen width, top lines from the screen top and bottom lines up from the screen bottom |
| `0010E600` | gfx_w28_c_draw_center_flash_quad | 0 | inherited from the handover, not reviewed |
| `0010EC20` | Particle_DrawAll | 2 | collects the active particles of memory_work_buf_primary into a list, then draws them in passes: model particles with flag 0x10, plain models, sprites (flag 0x20, GifPrim_DrawTexturedSpriteContext2), additive models (flag 4) after GsState_SetAlpha; clears particles whose timer ran out |
| `0010F1A0` | gfx_w32_g_copy_vram_1_to_0 | 0 | inherited from the handover, not reviewed |
| `0010F488` | gfx_w32_g_copy_vram_0_to_1 | 0 | inherited from the handover, not reviewed |
| `0010F768` | Vram_BackupFrame | 2 | copies the 640x224 frame the GS draws into (page 0x8C0 or 0 by context1_buffer_half) to the spare area at 0x1180 in 64x32 blocks through func_00115CE8 |
| `0010F898` | Vram_RestoreFrame | 2 | copies the spare area at 0x1180 back to the frame the GS draws into (0x8C0 or 0 by context1_buffer_half), the reverse of Vram_BackupFrame |
| `0010F9C8` | Vu1_UploadMicroprograms | 0 | inherited from the handover, not reviewed (handover note: uploads two VU1 microprogram VIF packets via DMA channel 1) |
| `0010FB18` | ModelCull_AllVmdPointsOutside | 3 | Projects every point of the model VMD stream through the view matrix and returns true if each point falls outside a screen or depth limit. |
| `0010FE20` | tex_ops_b_select_lod_packet | 0 | inherited from the handover, not reviewed |
| `0010FEB0` | tex_ops_b_check_depth_cull | 0 | inherited from the handover, not reviewed |
| `0010FF30` | ModelCull_Test | 2 | returns 1 when the model is beyond the per-axis cull distance (setting flag 2), too deep in view space, off screen for its distance band, or beyond the squared cull distance |
| `00110198` | ModelCull_TestWide | 2 | the ModelCull_Test checks with a wider mid-distance band (2400 instead of 1800) and screen margins |
| `00110418` | ModelCull_TestSmall | 2 | for models of radius under 200 only: returns 1 when off screen or too deep beyond 1200 units, and sets flag 0x80 beyond 3600 |
| `00110588` | GsState_SetStageDefaults | 2 | The stage setup routine calls it to set alpha and pixel tests for both contexts and to send the stage fog colour. |
| `00110678` | GsState_SetBlackFogDefaults | 3 | Sends alpha and test settings to both GS contexts and clears the FOGCOL register in the same packet. |
| `00110748` | GsState_SetAlpha | 3 | sends an A+D packet that clears PABE and writes ALPHA_1 or ALPHA_2 (by the context argument) from the A, B, C, D and FIX fields |
| `001107F8` | GsState_SetTest | 3 | sends an A+D packet writing TEST_1 or TEST_2 (by the context argument) from the eight TEST fields |
| `001108B8` | GsState_SetZbuf | 3 | sends an A+D packet writing ZBUF_1 or ZBUF_2 (by the context argument) from zbp, psm and zmsk |
| `00110948` | GsState_SetTexA | 0 | inherited from the handover, not reviewed (handover note: submits GS TEXA alpha expansion register packet) |
| `001109C8` | GsState_SetFogColor | 0 | inherited from the handover, not reviewed (handover note: submits GS FOGCOL RGB register packet) |
| `00110A50` | GsState_SetTex1 | 3 | sends an A+D packet writing TEX1_1 or TEX1_2 (by the context argument) from the seven TEX1 fields |
| `00110B00` | GsState_SetTex2 | 3 | sends an A+D packet writing TEX2_1 or TEX2_2 (by the context argument) from the six TEX2 fields |
| `00110BB0` | TimeOfDay_Tick | 0 | inherited from the handover, not reviewed (handover note: advances in-game time-of-day frame counter when unpaused) |
| `00110CB0` | TimeOfDay_UpdateLight | 3 | splits the clock frames into hour, minute, second and day, then (stage flag 0x120) blends the hourly sky colour table into the entity colour matrix, the sun direction into the light matrix (D_001F5880), the fog near distance and fog/clear colours |
| `00111348` | Actor_FindNearestInRange | 2 | Scans the stage active actor slots for a live actor (health > 0, model flag 4 clear) whose squared distance to pos is under range squared and smallest; writes sqrtf of it to out_dist and returns the slot, NULL when none |
| `00111480` | Vec_Distance3D | 3 | sqrtf of the squared x, y and z of the difference of its two vectors. |
| `001114E8` | Vec_DistanceXZ | 3 | sqrtf of the squared x and z of the difference of its two vectors. |
| `00111548` | Vec_AngleXZ | 3 | atan2f(dx, dz) of the difference of its two vectors: the heading in the ground plane. |
| `00111578` | Vec_AnglePitch | 3 | atan2f(dy, horizontal distance) of the difference of its two vectors. |
| `001115E0` | Math_StepToward | 3 | Adds 0.01 to *value when it is below the target and subtracts 0.01 otherwise: one step toward the target, not toward zero. |
| `00111620` | Vu0_ProjectWorldToScreen | 3 | Loads world_view_matrix with Vu0_LoadMatrix and projects its point to a screen position with Vu0_ProjectToScreen; it sets no model matrix. |
| `00111660` | Spell_FindStrongestElement | 2 | Both guard callbacks pass the incoming spell and select the largest of its first seven attack powers, the seven elements used by the damage calculation. |
| `001116A8` | Timer_CountOverflow | 0 | inherited from the handover, not reviewed (handover note: timer 0 overflow handler, increments timer_overflow_count) |
| `001116D0` | Timer_Restart | 0 | inherited from the handover, not reviewed (handover note: clears timer_overflow_count and resets T0_COUNT) |
| `001116E0` | Timer_GetTicks | 0 | inherited from the handover, not reviewed (handover note: returns elapsed timer 0 ticks at 60000 per overflow) |
| `00111700` | Texture_UploadChunkGuarded | 0 | inherited from the handover, not reviewed (handover note: guards chunk upload and uploads single TM2 texture) |
| `00111740` | Texture_UploadChunk | 0 | inherited from the handover, not reviewed (handover note: uploads TM2 texture chunk when requested and returns next chunk) |
| `00111778` | Texture_UnusedStub | 0 | inherited from the handover, not reviewed (handover note: no-op texture stub) |
| `00111780` | Texture_LoadTm2 | 3 | Reads the image dimensions and pixel format from the TM2 header and uploads the image plus the matching 16 or 256 colour palette to GS memory. |
| `001119B8` | Texture_SendTexFlush | 0 | inherited from the handover, not reviewed (handover note: sends GS TEXFLUSH command packet over GIF DMA channel 2) |
| `00111AB0` | Texture_UploadTableGuarded | 0 | inherited from the handover, not reviewed (handover note: guards table upload and uploads each TM2 chunk) |
| `00111B58` | Texture_UploadTableMode1 | 0 | inherited from the handover, not reviewed (handover note: submits mode-1 texture table pre-pass and uploads chunks) |
| `00111C10` | Texture_UploadTable | 0 | inherited from the handover, not reviewed (handover note: walks TM2 chunk table and optionally uploads entries) |
| `00111CB0` | Texture_UploadTableAll | 0 | inherited from the handover, not reviewed (handover note: walks TM2 chunk table and uploads all entries) |
| `00111D28` | tex_ops_a_load_vram_pair | 0 | inherited from the handover, not reviewed |
| `00111F50` | tex_ops_a_store_vram_pair | 0 | inherited from the handover, not reviewed |
| `00112160` | tex_ops_a_load_vram_half | 0 | inherited from the handover, not reviewed |
| `001122E8` | Texture_CaptureTableToSlot | 1 | Saves the GS area at 0x3C00/0x2240 to the scratchpad and stage_asset_buf_a+0x40000, uploads every chunk of the texture table, stores the result into the slot buffers D_002C48C0/D_002748C0 at slot, then loads the saved area back |
| `001124E8` | tex_ops_a_load_slot_buffers | 0 | inherited from the handover, not reviewed |
| `00112638` | ModelAnim_LoadMi2File | 3 | Reports an MI2 read failure and otherwise calls ModelAnim_BindClip with the supplied model and relocation flag. |
| `001126A0` | ModelAnim_BindClip | 3 | Stores an animation clip in the next slot of the model anim bank, relocates its track keyframe offsets and links the bones from the track child/sibling offsets |
| `001129B0` | ModelAnim_BindClipToNewBank | 3 | Allocates and zeroes an AnimBank from the arena cursor, then binds the clip as ModelAnim_BindClip does (keyframes always relocated) |
| `00112CC8` | ModelAnim_LoadMixFile | 3 | Reports a MIX read failure and otherwise calls ModelAnim_BindPack with the supplied model and relocation flag. |
| `00112D30` | ModelAnim_BindPack | 2 | Takes a 0x110-byte AnimBank from the arena tail (16-aligned, zeroed), sets model->anim_bank, then binds each of the pack header's clip_count clips with ModelAnim_BindClip and returns the end |
| `00112E18` | ModelAnim_BindStaticClip | 3 | The static animation pack loader calls this to relocate a clip and its child and sibling links into a fixed bone array and resolve the OP2 part links. |
| `00113110` | core_w28_a_bind_anim_pack_static | 0 | inherited from the handover, not reviewed |
| `001131C0` | ModelAnim_BlendHermite | 3 | Computes the cubic Hermite weights and calls Vector_WeightedSum4 on two keyframe vectors and their tangents. |
| `00113238` | ModelAnim_SelectClip | 3 | Sets the active animation slot, clears its frame timer and resets every bone to the first keyframe. |
| `00113288` | ModelAnim_IsClipFinished | 3 | Compares the animation timer with the duration of the active clip. |
| `001132B0` | ModelAnim_StepActiveClip | 2 | Finds each bone's key in the active slot's track by the bank frame timer, Hermite-blends the bone rotation and position between that key and the next, then advances the bank timer and wraps it past the clip duration |
| `00113460` | ModelAnim_BlendToClip | 3 | Moves bone positions and rotations towards the first keyframe and selects the animation slot when the active tracks settle. |
| `00113688` | ModelAnim_BlendToClipWithRotationLimits | 3 | Blends each active bone towards the first keyframe with lower and upper limits on each rotation step, selecting the clip once all six residuals meet their tolerances. |
| `00113920` | ModelAnim_CopyPartVerts | 2 | Aligns the arena to 16, copies every part's vertex vectors (part_defs[i].verts, vert_count) into it and points bones[i].verts at the copy; returns the arena end |
| `001139C8` | Model_CopyDrawPacket | 3 | Walks the model's mesh and strip packets, copies the resulting byte range into the alternate packet buffer and returns the next arena address. |
| `00113C30` | Model_FindFirstMarkerPosition | 3 | Finds the first red marker vertex in a model part and transforms its position by the corresponding bone matrix for effect and spell placement. |
| `00113ED8` | Model_FindMarkerPosition | 3 | The collision and player code supply a part and a skip count to select a marked strip and transform its vertex into world space. |
| `001141D0` | Model_CountMarkerStrips | 3 | Counts strips with a red marker in raw model data or the draw packet. Actor_TestTaggedBonesHitPlayer uses the result as the bound for its marker queries. |
| `00114450` | Model_FindPartBone | 3 | Maps the requested model part to the first matching bone in the active animation tracks, returning the part directly for unanimated or empty models and zero after an unsuccessful nonempty search. |
| `001144B8` | Model_GetPartFacingAngles | 3 | Resolves the part to a bone, transforms a forward vector without translation, and writes pitch and yaw from the result. |
| `001145F8` | ModelShadow_Draw | 3 | Builds the shadow view and part matrices and sends black strips with a fixed depth bias through the GIF packet buffers. |
| `00114C90` | tex_ops_c_nop | 0 | inherited from the handover, not reviewed |
| `00114C98` | tex_ops_c_run_active_callbacks | 0 | inherited from the handover, not reviewed |
| `00114E30` | stage_model_step_scroll_phase | 0 | inherited from the handover, not reviewed |
| `00115000` | stage_model_wave_scroll_phase | 0 | inherited from the handover, not reviewed |
| `00115038` | stage_model_draw_alt_pass | 0 | inherited from the handover, not reviewed |
| `001150C8` | Model_ApplyPointLight | 3 | Transforms the light into each mesh's coordinates, adds colour scaled by the squared distance inside the radius and restores the original vertex colour outside it. |
| `001155C8` | core_w29_a_set_packet_tex0_context2 | 0 | inherited from the handover, not reviewed |
| `00115670` | core_w29_a_set_packet_prim_bits | 0 | inherited from the handover, not reviewed |
| `00115700` | ModelPacket_SetColor | 2 | copies the given vector into the colour quadword of every vertex of every strip of the model packet; gfx_reset_all_model_colors passes its colour |
| `00115800` | ModelPacket_SetMeshColor | 2 | ModelPacket_SetColor restricted to one mesh index, the other meshes only skipped |
| `00115968` | ModelPacket_MirrorAxes | 2 | adds to every vertex position its product with 2*((0,0,0,1) - axis), negating the components whose axis entry is 1 |
| `00115CE8` | GsVram_CopyRectReverse | 3 | Same GS local-to-local copy packet as GsVram_CopyRect but with TRXPOS direction 3 (from the lower right), used by GsVram_ShiftDown and GsVram_ShiftLeft for overlapping copies |
| `00115E48` | GsVram_ShiftDown | 3 | Saves the bottom rows in scratchpad memory, shifts the rectangle down and restores the rows at the top. |
| `00115FE0` | GsVram_ShiftLeft | 3 | Saves the left columns, copies from source X equal to the shift to destination X zero and restores the saved columns at the right. |
| `00116140` | GsVram_CopyRect | 3 | Builds a BITBLTBUF/TRXPOS/TRXREG/TRXDIR=2 A+D GIF packet from its source and destination rectangle arguments (transmission from the top left), sends it and waits for the GIF |
| `00116298` | GsVram_ShiftUp | 3 | Stores the top shift_y rows of a VRAM area to the scratchpad, copies the rest up by shift_y with the GS local-to-local copy and loads the saved rows back at the bottom, as GsVram_ShiftDown and GsVram_ShiftLeft do for the other directions |
| `001163F8` | Stage_CheckArrayFile | 2 | The file check is followed by the filename and ARRAY read error strings on failure, and the buffer is returned. |
| `00116450` | Stage_LoadFile | 3 | Reads the stage archive entry, binds model and animation data to spawn slots, installs script and texture tables, relocates the sound banks and returns the arena cursor. |
| `00117418` | Stage_BeginPlay | 2 | Called by main after the stage load: points stage_control and the stage slot globals at the arrays memory_arena laid out, starts the script VMs on the stage script, places the camera at the saved camera anchor, links each model to its linked model and restores the saved prop and actor placements |
| `00117630` | Stage_DrawOpaqueModels | 2 | Draws the first pass of stage models, props, dropped items and actors, excluding the second pass flag and collecting the shadow receivers and casters. |
| `00117F88` | stage_shift_overlay_queue | 0 | inherited from the handover, not reviewed |
| `00117FC0` | Stage_DrawTranslucentModelsAndOverlays | 3 | Draws the second model pass for flag 0x40, actor fades, particles, status effects, screen transitions and letterbox bars. |
| `00118FF8` | Stage_LoadLightAndFog | 2 | Called by Stage_BeginPlay: builds the four GS clear RGBAQ words and the colour matrix rows from the stage header, keeps the base light and colour matrices for the time-of-day blend, loads the light matrix rows and saves the clear colour, fog vector and fog colour that ScriptOp_RestoreStageColors restores. |
| `00119318` | Stage_AllocateModelSlots | 3 | Carves model, prop, actor, item and linked model arrays from the supplied base and returns the address after the last array. |
| `00119458` | Stage_SelectTextureTable | 2 | Uploads memory_arena tex_table (argument 1) or alt_tex_table (otherwise) with Texture_UploadTableAll, stores the VRAM texture pages and records which one is active in game_work_state; called from the script camera opcode |
| `001194B8` | stage_clear_effect_slots | 0 | inherited from the handover, not reviewed |
| `00119510` | game_loop_c_clear_effect_slots | 0 | inherited from the handover, not reviewed |
| `00119568` | core_w44_d_sync_slot_transforms | 0 | inherited from the handover, not reviewed |
| `00119670` | Stage_InitModelFromSpawn | 3 | Copies a spawn record's transform, render flags, optional colour and packet vector into the model, builds its world transform and resets the fade and animation state. |
| `001197B8` | Stage_CullModelsByArea | 2 | When game_work_state.cur_area changes, sets model flag 0x20 (the culled flag actor_culling.c tests) on every stage model whose spawn record area is neither the current area nor in the current area 0xFF-terminated visible list, and clears it on the others |
| `001198B0` | game_loop_c_noop_a | 0 | inherited from the handover, not reviewed |
| `001198B8` | game_loop_c_noop_b | 0 | inherited from the handover, not reviewed |
| `001198C0` | game_loop_c_call_stage_hook | 0 | inherited from the handover, not reviewed |
| `001198E0` | game_loop_c_noop_c | 0 | inherited from the handover, not reviewed |
| `001198E8` | Stage_DrawActorShadows | 3 | Selects actor casters for each stage receiver, scales the shadow by floor height and sends the linked surface and caster to the model draw routine. |
| `00119C00` | game_loop_c_noop_d | 0 | inherited from the handover, not reviewed |
| `00119C08` | game_loop_c_set_render_masks | 0 | inherited from the handover, not reviewed |
| `00119D10` | core_w43_i_init_player_render | 0 | inherited from the handover, not reviewed |
| `00119DF0` | Ring_UpdateAccessoryFlags | 2 | Clears game_work_state.mode_flags and sets one bit per accessory ring id in equipped_rings[5..9]; the bits are read by the ring charge speed (0x100), the game clock (0x200) and the level-up code (0x400) |
| `00119F30` | core_w43_i_reset_camera_vectors | 0 | inherited from the handover, not reviewed |
| `00119FE0` | Player_UpdateControls | 3 | The main loop calls this once per active frame to interpret the pad, move the player and camera, select rings, cast spells and initiate swings. |
| `0011B9D0` | Player_YawStepToward | 3 | Returns the turn from angle towards the ground-plane heading from one point to another (Vec_AngleXZ), wrapped into -PI..PI and clamped to plus or minus max_step. |
| `0011BAB0` | Player_PitchStepToward | 3 | Returns the turn from angle towards the pitch from one point to another (Vec_AnglePitch), wrapped into -PI..PI and clamped to plus or minus max_step. |
| `0011BB90` | Player_StepFreeFlyCamera | 2 | Dead code (no caller or pointer): moves and turns the camera from the held pad buttons with eased step counters, can follow the scripted camera path, then builds the camera matrices like Player_StepDeathCamera. |
| `0011C3A8` | Player_StepWalkCycle | 2 | advances player_render_work.walk_phase modulo 40 while moving, sets the Walk option bob height from it, and every fourth cycle with mode flag 0x800 calls Player_GainExp(1, 1) |
| `0011C518` | Player_ApplyPlatformDelta | 3 | Player_UpdateControls calls it when the platform flag is set to add the model displacement to the camera and eye height and refresh the position anchor. |
| `0011C598` | Player_DecayCameraRecoil | 3 | The recoil branch in Player_UpdateControls calls it to damp camera pitch and clear both recoil flags at the threshold or after 30 frames. |
| `0011C620` | Player_FallToFloor | 2 | moves player_render_work.eye_height_offset down to floor_height with a fall_frames-squared speed, plays the landing sounds and adds fall damage after more than 16 frames |
| `0011C7A0` | Player_ClimbToFloor | 2 | the mirror of Player_FallToFloor: raises eye_height_offset up to floor_height with a climb_frames-squared speed, no sound or damage |
| `0011C858` | Player_StepWeaponModel | 3 | Animates and lights the equipped model, saves its two trail markers and tests the swing against actors during the active frames. |
| `0011CB58` | Player_StepDeathCamera | 2 | Forces the hp to 0, lowers the eye height every frame, swings the camera pitch towards HALF_PI and rebuilds the view matrices; the per-frame player update runs it in place of the controls. |
| `0011CE58` | Actor_SetDistantTargets | 3 | Ring 0x2F redirects actors without flag 8 to the fixed far position, copying the position and camera rotation into each controller. |
| `0011CEF8` | Actor_RestoreCameraTargets | 3 | When the aura timer expires the frame tick calls this loop to point every active slot back at the camera position and rotation. |
| `0011F818` | Collision_MoveActors | 3 | Pushes apart actor and player cylinders, tests stage and prop triangles, and applies the resulting floor heights to falling and climbing actors. |
| `00120B30` | Actor_FallToFloor | 2 | Moves the actor model down toward ActorCtrl.floor_height with a speed growing with the square of the fall frame count (clamped to 4..32) and clears the falling flag on landing, like Player_FallToFloor does for the player |
| `00120BE0` | Actor_ClimbToFloor | 2 | Twin of Actor_FallToFloor that moves the actor up to ActorCtrl.floor_height (speed n*n/8+1, at most 8) and sets the climbing flag, like Player_ClimbToFloor |
| `00120C78` | core_w33_i_noop | 0 | inherited from the handover, not reviewed |
| `00120C80` | core_w33_i_check_bone_player_hit | 0 | inherited from the handover, not reviewed |
| `00120D08` | core_w33_i_check_spell_actor_hit | 0 | inherited from the handover, not reviewed |
| `00120DA0` | Actor_TestTaggedBonesHitPlayer | 2 | Walks the 32 bone tags of the actor data and, for each tag of the given kind, tests every marker point of that bone against the player cylinder (core_w45_d_point_cylinder); returns 1 on the first hit, 0 at the 0xFF end tag |
| `00120EF0` | Collision_CheckWeaponHits | 3 | Player_StepWeaponModel calls this during a swing to test the weapon trail against actor cylinders, apply each target's hit response and calculate damage once per swing. |
| `00121438` | Collision_FindStageFloor | 3 | Tests a vertical drop against the selected stage side's hit meshes, writes the floor height and returns the strip kind plus one or zero for no hit. |
| `001220A0` | Collision_SetActorFloorHeights | 3 | The stage reset calls this after placing the player to set each active controller's floor height from the highest supporting floor or the actor's current height. |
| `00122580` | Collision_FindPropFloors | 3 | Checks the prop positions against stage triangle groups and records the supporting model index for each landed prop. |
| `00122988` | core_w45_h_test_point_capsule | 0 | inherited from the handover, not reviewed |
| `00122B68` | Collision_TestSphereTriangle | 3 | Clears the scratchpad hit flag, takes the plane distance of a centre point to a triangle and stops when it is not under the radius, then tests the foot point with barycentric weights and else the three edges as capsules (core_w45_h_test_point_capsule with the squared radius); writes hit, distance and contact point to the collision result |
| `00122FD8` | Collision_TestCylinderTriangle | 3 | Tests an upright cylinder against a triangle plane and its three edges and writes the contact and unit normal to the collision result. |
| `00123708` | Collision_TestRayTriangle | 3 | Clears the scratchpad hit flag, returns when the direction is parallel to the triangle plane, takes the distance along the direction to the plane and rejects it below zero or beyond the given maximum, then tests the hit point with barycentric weights on the dominant-axis plane; writes hit, distance and point to the collision result |
| `001239B0` | core_w45_d_drop_onto_triangle | 0 | inherited from the handover, not reviewed |
| `00123BA8` | Model_IsBeyondRangeXZ | 3 | returns 1 when the point lies outside the square or the circle of the given radius around the model position in x/z, else 0 |
| `00123C28` | core_w45_d_cylinder_cylinder | 0 | inherited from the handover, not reviewed |
| `00123D70` | core_w45_d_point_cylinder | 0 | inherited from the handover, not reviewed |
| `00123DF8` | Collision_TestSegmentCylinder | 3 | Tests the segment from an origin along a unit direction for a length against an upright cylinder (base point, radius, height): rejects it by height and reach, projects the cylinder axis onto the horizontal path, and writes hit, the distance along the segment to the cylinder wall and the contact point to the collision result; the dive attack of collision_w47_h tests its path against the player cylinder |
| `00124370` | game_loop_b_sphere_cylinder | 0 | inherited from the handover, not reviewed |
| `001245A8` | Player_FindInteractionTarget | 3 | Casts the view ray against actors and props and checks nearby stage items and drops, storing the interaction target and pickup index. |
| `00124BE8` | Player_UpdateItemPickup | 2 | Called each frame from main while the pickup view runs (started by the action button on an item target without a script): holds the targeted item or drop in front of the camera turned towards it and shows its name; a second press pulls it in, and once it arrives it is added to the stock, removed from the stage and the function returns 1. |
| `00125330` | core_w32_d_reset_stage_and_spells | 0 | inherited from the handover, not reviewed |
| `001254E8` | core_w32_d_noop_a | 0 | inherited from the handover, not reviewed |
| `001254F0` | core_w32_d_noop_b | 0 | inherited from the handover, not reviewed |
| `00125790` | core_w32_d_load_stage_model_pair | 0 | inherited from the handover, not reviewed |
| `001257E8` | core_w32_d_load_stage_model_slot_12 | 0 | inherited from the handover, not reviewed |
| `00125818` | gfx_enable_stage_model_groups | 0 | inherited from the handover, not reviewed |
| `00125A00` | gfx_enable_stage_model_range | 0 | inherited from the handover, not reviewed |
| `00125AF0` | gfx_trigger_scene_subflag_group | 0 | inherited from the handover, not reviewed |
| `00125B68` | gfx_reset_all_model_colors | 0 | inherited from the handover, not reviewed |
| `00125C10` | gfx_set_primary_subflag | 0 | inherited from the handover, not reviewed |
| `00125C28` | gfx_alloc_stage_slot_14700 | 0 | inherited from the handover, not reviewed |
| `00125C60` | gfx_mark_special_prop_models | 0 | inherited from the handover, not reviewed |
| `00125CC0` | Stage_EnableFirstActorEnvironmentMap | 3 | The stage 53 init hook sets the environment pass flag on every bone of actor slot zero, and the lit draw tests this flag before generating reflection coordinates and drawing a second pass. |
| `00126190` | gfx_spawn_stage_particles_c | 0 | inherited from the handover, not reviewed |
| `00126250` | Stage_InitOrbActorFlags | 2 | Sets the actor slot flags for the stage whose update hook controls the orb display, with a separate setting for slot 9. |
| `00126338` | Stage_Update | 2 | calls stage_update_table[current_stage_id] each frame, then the item-use and examine buttons (func_0012AA70, func_001BCE20) and the turn of a sky model when stage_control asks; called from main |
| `00126510` | gfx_stage_nop_a | 0 | inherited from the handover, not reviewed |
| `00126518` | gfx_stage_nop_b | 0 | inherited from the handover, not reviewed |
| `00126728` | Stage_BobFloatingModels | 2 | moves stage models 0x236-0x272 up and down by a sine of the frame counter and animates the packets of models 0x236 and 0x2C9; a stage update table hook |
| `00126828` | Stage_CenterModelsOnCamera | 2 | puts stage models 0 and 1 at the camera x and z each frame, turns model 1 slowly and sets or clears their flags by the camera z; a stage update table hook |
| `001268F0` | gfx_update_ambient_lightning | 0 | inherited from the handover, not reviewed |
| `00126968` | gfx_rotate_stage_gears | 0 | inherited from the handover, not reviewed |
| `001269A0` | gfx_stage_nop_c | 0 | inherited from the handover, not reviewed |
| `001269A8` | gfx_update_pendulum_stage | 0 | inherited from the handover, not reviewed |
| `00126A78` | Stage_SlideAndWrapModels | 2 | Moves 16 stage models 8 units along -z each frame, wrapping them from -1700 back to 3000 and tilting them past -1400; with the flag at 0x20006B set it holds them at their spawn z instead. |
| `00126E40` | Stage_SpinProps | 3 | adds 0.005 to the yaw of stage props 0x35-0x44 each frame, wrapped to [-PI, PI]; a stage update table hook |
| `00126EB0` | gfx_scroll_stage_slot_14700 | 0 | inherited from the handover, not reviewed |
| `00126F00` | Stage_SpawnViewParticle | 2 | spawns particle 0x5D/0x3B at a random distance up to 800 along the camera view direction, jittered 1200 in x and z; a stage update table hook |
| `00127180` | entity_act_a_set_boss_flag | 0 | inherited from the handover, not reviewed |
| `00127658` | entity_act_a_scroll_tex_and_shift_vram | 0 | inherited from the handover, not reviewed |
| `00127840` | Texture_LoadAltTableTm2 | 3 | Loads the TM2 image at the 1-based index of the alternate stage texture table (memory_arena->alt_tex_table) through Texture_LoadTm2. |
| `00127868` | Stage_UpdateOrbDisplay | 2 | The paired stage update hook finds the item model for each active orb, updates its transform and submits its draw packet. |
| `00128928` | entity_act_a_shift_vram_large | 0 | inherited from the handover, not reviewed |
| `00128A08` | entity_act_a_noop_a | 0 | inherited from the handover, not reviewed |
| `00128A10` | entity_act_a_noop_b | 0 | inherited from the handover, not reviewed |
| `00128A18` | Stage_DrawRippleOverlay | 2 | The stage draw table selects this hook to submit three overlapping quads with a sine-driven offset when the stage flag is set. |
| `00128EB0` | entity_act_b_nop_a | 0 | inherited from the handover, not reviewed |
| `001298F8` | entity_act_b_nop_b | 0 | inherited from the handover, not reviewed |
| `00129ED8` | entity_act_b_clear_owner_particles | 0 | inherited from the handover, not reviewed |
| `00129F18` | entity_act_b_clear_particle_pool_b | 0 | inherited from the handover, not reviewed |
| `00129F78` | Light_SetBrightnessMode | 2 | Sets the colour matrix diagonal to 1, 0.5, 0.48 or 0.35 and the GS clear colour by a mode switch. |
| `0012A140` | entity_act_b_set_light_colors | 0 | inherited from the handover, not reviewed |
| `0012A320` | ItemDrop_ResetStage | 2 | The stage reset calls it to initialise dropped items and set model flags according to each item's kind and taken bit. |
| `0012A450` | ItemDrop_Spawn | 2 | Takes a free item_drops slot, copies the stage item model whose model_id matches into its model at pos/rot and builds its world matrix; kind 1 drops it to the floor height (Collision_FindStageFloor); ItemDrop_Update in the same unit updates these drops |
| `0012A658` | ItemDrop_Update | 2 | Called every frame from main: moves the falling item drops (item_drops, spawned by func_0012A450 when an enemy dies) and bounces them on the floor, then shows or hides the stage item models from their taken bits. |
| `0012A8C8` | Inventory_AddItem | 2 | script op passes item id and count; adds count to the item, ring, ring-stock or magic table by id range and clamps 0..99 |
| `0012AA70` | Item_Use | 3 | the main loop calls it with item_use_request.item_id and the active item; it takes one of the item stock and applies the effect of the item use kind (HP, MP, ailment cures, element experience) |
| `0012B020` | entity_w41_c_add_hp | 0 | inherited from the handover, not reviewed |
| `0012B058` | entity_w41_c_add_mp | 0 | inherited from the handover, not reviewed |
| `0012B090` | entity_w41_c_add_element_exp | 0 | inherited from the handover, not reviewed |
| `0012B0D0` | Actor_ResetAnimPose | 3 | Puts every bone back on the first key of animation 0 (position, rotation, scale copied, channel 1, frame 0) and clears the eight channel anims to 0xFF. |
| `0012B180` | entity_act_c_get_anim_duration | 0 | inherited from the handover, not reviewed |
| `0012B1B8` | entity_act_c_set_bone_channel_mask_range | 0 | inherited from the handover, not reviewed |
| `0012B1F0` | entity_act_c_advance_ctrl_masked | 0 | inherited from the handover, not reviewed |
| `0012B208` | entity_act_c_advance_ctrl | 0 | inherited from the handover, not reviewed |
| `0012B218` | entity_act_c_step_ctrl_masked | 0 | inherited from the handover, not reviewed |
| `0012B238` | entity_act_c_step_ctrl | 0 | inherited from the handover, not reviewed |
| `0012B240` | Actor_AdvanceAnim | 3 | Advances the frame timer of every bone in the channel mask by frame_step, eases the bone toward the Hermite-interpolated keyframe pose by blend, and loops or holds a clip that ran out. |
| `0012B540` | Actor_PlayAnim | 3 | Checks the id against the bank clip count, sets the channel loop/active bits and channel anim, and restarts every bone of the channel at keyframe 0 (entity_act_c_try_play_anim plays through it). |
| `0012B5F8` | entity_act_c_seek_anim | 0 | inherited from the handover, not reviewed |
| `0012B6B0` | entity_act_c_try_play_anim | 0 | inherited from the handover, not reviewed |
| `0012B7C0` | entity_act_c_blend_channels | 0 | inherited from the handover, not reviewed |
| `0012B890` | entity_act_c_blend_or_play | 0 | inherited from the handover, not reviewed |
| `0012B930` | entity_act_c_step_blend_and_play | 0 | inherited from the handover, not reviewed |
| `0012BA30` | entity_act_c_is_anim_finished | 0 | inherited from the handover, not reviewed |
| `0012BAE0` | entity_act_c_blend_pose | 0 | inherited from the handover, not reviewed |
| `0012BCE0` | entity_w36_h_clamp_pos_xz_box | 0 | inherited from the handover, not reviewed |
| `0012BDA8` | entity_w36_h_clamp_pos_cylinder | 0 | inherited from the handover, not reviewed |
| `0012BEC8` | entity_w36_h_clamp_y | 0 | inherited from the handover, not reviewed |
| `0012BF08` | entity_w47_d_clamp_pos_radius | 0 | inherited from the handover, not reviewed |
| `0012C020` | entity_w36_h_anchor_side_sign | 0 | inherited from the handover, not reviewed |
| `0012C098` | entity_w47_d_project_check_bounds | 0 | inherited from the handover, not reviewed |
| `0012C128` | Actor_IsPointBehindXZ | 3 | Tests whether the XZ vector from the point to the actor has a positive dot product with the actor model Z axis. |
| `0012C190` | Actor_CanPursueTarget | 2 | HomeReturn_WalkHome resumes strafing if the target lies within roaming bounds or the actor passes the anchor direction test. |
| `0012C208` | Actor_AttackPlayer | 3 | Selects an actor attack, computes damage against the player, accumulates pending damage and plays the hit sound on a nonzero result. |
| `0012C2E8` | Actor_HasTaggedBoneInFrameRange | 3 | Scans tagged sound entries for a valid bone with a frame timer in the inclusive range. |
| `0012C360` | Actor_SpawnSpell | 3 | Uses the caster index and actor attack, resolves a spell definition by ID and stores that definition on the newly allocated spell. |
| `0012C3E8` | Actor_SpawnSpellAtTargetOffset | 3 | Offsets the aim point using target yaw and height and converts the resulting direction to a spell rotation. |
| `0012C500` | Actor_SpawnSpellInDirection | 3 | Converts a supplied direction to wrapped angles and passes them to the same spell spawn as Actor_SpawnSpellAtTargetOffset. |
| `0012C578` | entity_w44_e_spawn_aimed_bone_spell | 0 | inherited from the handover, not reviewed |
| `0012C630` | entity_w31_a_spawn_aimed_bone_spell | 0 | inherited from the handover, not reviewed |
| `0012C718` | entity_w31_a_spawn_bone_spell_simple | 0 | inherited from the handover, not reviewed |
| `0012C778` | entity_w31_a_build_actor_view_matrix | 0 | inherited from the handover, not reviewed |
| `0012C788` | entity_w31_a_update_actor_matrices | 0 | inherited from the handover, not reviewed |
| `0012C7B8` | entity_w31_a_build_bone_matrix | 0 | inherited from the handover, not reviewed |
| `0012C8D0` | entity_w31_a_update_bone_tree | 0 | inherited from the handover, not reviewed |
| `0012C938` | entity_w31_a_bone_offset_to_local | 0 | inherited from the handover, not reviewed |
| `0012C9D8` | entity_w31_a_bone_offset_to_world_neg | 0 | inherited from the handover, not reviewed |
| `0012CA68` | entity_w31_a_actor_forward_offset | 0 | inherited from the handover, not reviewed |
| `0012CAD8` | entity_w31_a_copy_bone_matrix | 0 | inherited from the handover, not reviewed |
| `0012CAF0` | entity_w31_a_copy_bone_pos | 0 | inherited from the handover, not reviewed |
| `0012CB08` | entity_w31_a_get_bone_pos_and_angles | 0 | inherited from the handover, not reviewed |
| `0012CB70` | Actor_WorldToLocalPos | 3 | Subtracts the actor position from a world point and rotates the difference into the actor frame (transposed view matrix). |
| `0012CBF8` | entity_w31_a_world_to_bone_local | 0 | inherited from the handover, not reviewed |
| `0012CC68` | Actor_CalcBoneTargetAngles | 3 | Transforms a world point into a bone frame (entity_w31_a_world_to_bone_local) and writes its pitch and yaw (atan2f), returning the yaw. |
| `0012CD08` | entity_w31_a_calc_bone_aim_yaw_wrapped | 0 | inherited from the handover, not reviewed |
| `0012CE18` | entity_w31_a_calc_target_yaw_diff | 0 | inherited from the handover, not reviewed |
| `0012CE88` | Actor_CalcStrafeSign | 2 | Returns +1/-1: toward the anchor when the actor is out of its bounds, else from the sign of the target yaw difference; callers scale strafe speeds by it (entity_actor_move_strafe in map_w44_a2.c). |
| `0012CF90` | entity_get_bone_target_band | 0 | inherited from the handover, not reviewed |
| `0012D138` | Actor_CalcTargetBand | 3 | Returns 4 when the target is beyond ActorTargetRange.max_y in height or max_angle in yaw, else the first of the four distance thresholds the XZ distance is within (4 if none); entity_ctrl_get_target_band returns it. |
| `0012D2D8` | entity_dir_from_player | 0 | inherited from the handover, not reviewed |
| `0012D318` | entity_actor_move_local | 0 | inherited from the handover, not reviewed |
| `0012D388` | entity_actor_move_forward | 0 | inherited from the handover, not reviewed |
| `0012D3B8` | entity_actor_move_strafe | 0 | inherited from the handover, not reviewed |
| `0012D3E8` | entity_set_velocity_toward | 0 | inherited from the handover, not reviewed |
| `0012D470` | entity_ctrl_add_local_velocity | 0 | inherited from the handover, not reviewed |
| `0012D568` | entity_clamp_vector_length | 0 | inherited from the handover, not reviewed |
| `0012D600` | Aim_ClampDirection | 3 | Takes the pitch and yaw of a direction (atan2f), clamps them to the given limits and, if either was clamped, rebuilds the direction from the clamped angles with its old length; returns whether it clamped (AimLimits callers). |
| `0012D7C0` | entity_ctrl_add_forward_xz_vel | 0 | inherited from the handover, not reviewed |
| `0012D8B8` | entity_ctrl_add_strafe_xz_vel | 0 | inherited from the handover, not reviewed |
| `0012D9B8` | entity_ctrl_apply_vertical_step | 0 | inherited from the handover, not reviewed |
| `0012DA18` | entity_w48_a_calc_jump_frames | 0 | inherited from the handover, not reviewed |
| `0012DA68` | entity_lerp_actor_yaw | 0 | inherited from the handover, not reviewed |
| `0012DAF8` | entity_turn_toward_pos | 0 | inherited from the handover, not reviewed |
| `0012DB88` | entity_build_xz_basis | 0 | inherited from the handover, not reviewed |
| `0012DC10` | entity_aim_bone_euler | 0 | inherited from the handover, not reviewed |
| `0012DDA0` | Bone_AimAtPoint | 2 | Builds an aim basis from the bone (in its parent frame) toward a world point, clamped by AimLimits, and eases the bone rotation toward it (Bone_EaseRotTowardMatrix); entity_aim_bone_clamped_deg wraps it with limits in degrees. |
| `0012DF30` | entity_aim_bone_clamped_deg | 0 | inherited from the handover, not reviewed |
| `0012DF90` | Bone_AimAtPointDeg | 2 | As Bone_AimAtPoint with the limits given in degrees and a pitch offset in degrees applied to the basis (entity_act_h_rot_matrix_x) before easing. |
| `0012E198` | entity_calc_aim_euler | 0 | inherited from the handover, not reviewed |
| `0012E320` | entity_ping_pong_deg | 0 | inherited from the handover, not reviewed |
| `0012E3B0` | entity_set_step_state | 0 | inherited from the handover, not reviewed |
| `0012E3C8` | entity_set_step_handler | 0 | inherited from the handover, not reviewed |
| `0012E428` | entity_w49_c_find_nearest_peer | 0 | inherited from the handover, not reviewed |
| `0012E488` | entity_find_nearest_peer_node | 0 | inherited from the handover, not reviewed |
| `0012E568` | entity_rand_range | 0 | inherited from the handover, not reviewed |
| `0012E5C0` | entity_rand_signed_range | 0 | inherited from the handover, not reviewed |
| `0012E640` | entity_rand_range_f32 | 0 | inherited from the handover, not reviewed |
| `0012E6B8` | entity_act_h_rand_signed_range_f32 | 0 | inherited from the handover, not reviewed |
| `0012E750` | entity_act_h_project_fixed4_check_z | 0 | inherited from the handover, not reviewed |
| `0012E7B0` | entity_act_h_wrap_angle_diff | 0 | inherited from the handover, not reviewed |
| `0012E820` | entity_act_h_ease_angle_toward | 0 | inherited from the handover, not reviewed |
| `0012E908` | entity_act_h_step_angle_toward | 0 | inherited from the handover, not reviewed |
| `0012EA28` | entity_act_h_ease_f32_clamped | 0 | inherited from the handover, not reviewed |
| `0012EA78` | entity_act_h_add_clamped_s32 | 0 | inherited from the handover, not reviewed |
| `0012EAB8` | entity_act_h_add_clamped_f32 | 0 | inherited from the handover, not reviewed |
| `0012EAF8` | entity_act_h_transpose_matrix | 0 | inherited from the handover, not reviewed |
| `0012EB60` | entity_act_h_rot_matrix_x | 0 | inherited from the handover, not reviewed |
| `0012EBB0` | Matrix_ToEulerZYX | 2 | As Matrix_ToEulerYZX with the Z angle taken first (atan2f of the X axis in the XY plane) and the Y angle second; when the X axis points backwards the angles are flipped by PI. |
| `0012EEB0` | Matrix_ToEulerYZX | 2 | Copies a matrix without its translation, takes the Y angle from the rotated X axis (atan2f), the Z angle from its height, undoes both (sceVu0RotMatrixY/Z) and takes the X angle from the Z axis; all three wrapped to -PI..PI. |
| `0012F158` | entity_get_target_vec | 0 | inherited from the handover, not reviewed |
| `0012F160` | Bone_EaseRotTowardMatrix | 2 | Converts a matrix to three angles (entity_get_target_vec -> func_0012EEB0) and eases each of the given angles toward them (entity_act_h_ease_angle_toward); func_0012DDA0/func_0012DF90 pass bones[i].rot. |
| `0012F1D8` | DebugTune_EditS16 | 3 | Debug value editor: once per frame, select toggles it, debug up/down move a cursor over the entries (skipping NULL values) and left/right step the chosen value in its range with entity_w46_h_step_s16_range. |
| `0012F2F0` | DebugTune_EditS32 | 3 | Debug value editor: once per frame, select toggles it, debug up/down move a cursor over the entries (skipping NULL values) and left/right step the chosen value in its range with debug_adjust_s32. |
| `0012F418` | DebugTune_EditF32 | 3 | Debug value editor: once per frame, select toggles it, debug up/down move a cursor over the entries (skipping NULL values) and left/right step the chosen value in its range with debug_adjust_f32. |
| `0012F540` | debug_tune_f32_default | 0 | inherited from the handover, not reviewed |
| `0012F550` | debug_adjust_f32 | 0 | inherited from the handover, not reviewed |
| `0012F5F8` | debug_adjust_s32 | 0 | inherited from the handover, not reviewed |
| `0012F688` | entity_w46_h_step_s16_range | 0 | inherited from the handover, not reviewed |
| `0012F740` | entity_w46_h_step_u8_range | 0 | inherited from the handover, not reviewed |
| `0012F7E0` | entity_motion_op_b540 | 0 | inherited from the handover, not reviewed |
| `0012F808` | entity_motion_op_b5f8 | 0 | inherited from the handover, not reviewed |
| `0012F838` | entity_motion_slot_b5f8 | 0 | inherited from the handover, not reviewed |
| `0012F870` | entity_motion_primary_b5f8 | 0 | inherited from the handover, not reviewed |
| `0012F8A0` | entity_motion_op_b6b0 | 0 | inherited from the handover, not reviewed |
| `0012F8C8` | entity_motion_op_b890 | 0 | inherited from the handover, not reviewed |
| `0012F900` | entity_motion_op_b930 | 0 | inherited from the handover, not reviewed |
| `0012F938` | entity_motion_op_ba30 | 0 | inherited from the handover, not reviewed |
| `0012F958` | entity_motion_op_bae0 | 0 | inherited from the handover, not reviewed |
| `0012F978` | entity_set_part_flag | 0 | inherited from the handover, not reviewed |
| `0012F990` | entity_play_sfx | 0 | inherited from the handover, not reviewed |
| `0012F9C0` | Actor_PlaySfx | 3 | plays the actor sound sfx_ids[16 + index] with its packed parameter pair sfx_params[index] at the actor position through sound_ops_a_play_se_3d with the fixed range 2500, as Actor_PlaySfxRange does with a caller-given range |
| `0012FA18` | Actor_PlaySfxRange | 3 | plays the actor sound sfx_ids[16 + index] with its packed parameter pair sfx_params[index] at the actor position through sound_ops_a_play_se_3d, with the range the caller gives |
| `0012FA68` | entity_play_sfx_1c4 | 0 | inherited from the handover, not reviewed |
| `0012FAA8` | entity_play_sfx_1c6 | 0 | inherited from the handover, not reviewed |
| `0012FAE8` | entity_alloc_voice | 0 | inherited from the handover, not reviewed |
| `0012FB48` | entity_free_voice | 0 | inherited from the handover, not reviewed |
| `0012FB90` | entity_w46_h_clamp_and_check_pos | 0 | inherited from the handover, not reviewed |
| `0012FBE8` | entity_try_apply | 0 | inherited from the handover, not reviewed |
| `0012FCA0` | entity_ctrl_spawn_effect_at_actor | 0 | inherited from the handover, not reviewed |
| `0012FD10` | entity_ctrl_spawn_bone_back_fx | 0 | inherited from the handover, not reviewed |
| `0012FD70` | entity_ctrl_spawn_bone_offset_fx | 0 | inherited from the handover, not reviewed |
| `0012FE10` | entity_ctrl_spawn_bone_up_fx | 0 | inherited from the handover, not reviewed |
| `0012FE48` | entity_ctrl_spawn_local_effect | 0 | inherited from the handover, not reviewed |
| `0012FEB8` | entity_spawn_effect_simple | 0 | inherited from the handover, not reviewed |
| `0012FEE0` | entity_actor_spawn_local_effect | 0 | inherited from the handover, not reviewed |
| `0012FF38` | entity_spawn_effect_type_7e | 0 | inherited from the handover, not reviewed |
| `0012FF78` | entity_w46_h_spawn_spell_params | 0 | inherited from the handover, not reviewed |
| `0012FFD8` | entity_actor_calc_local_delta | 0 | inherited from the handover, not reviewed |
| `00130040` | entity_actor_calc_forward_delta | 0 | inherited from the handover, not reviewed |
| `001300B0` | entity_actor_calc_strafe_delta | 0 | inherited from the handover, not reviewed |
| `00130120` | entity_bone_offset_xz_to_world | 0 | inherited from the handover, not reviewed |
| `00130150` | entity_bone_offset_yz_to_world | 0 | inherited from the handover, not reviewed |
| `00130180` | entity_actor_world_to_local_delta | 0 | inherited from the handover, not reviewed |
| `001301F8` | entity_ctrl_abs_target_angle | 0 | inherited from the handover, not reviewed |
| `00130258` | entity_ctrl_yaw_diff_to_target | 0 | inherited from the handover, not reviewed |
| `001302C8` | entity_ctrl_abs_yaw_diff_to_target | 0 | inherited from the handover, not reviewed |
| `00130378` | entity_calc_xz_yaw | 0 | inherited from the handover, not reviewed |
| `001303A8` | entity_actor_yaw_diff_to_pos | 0 | inherited from the handover, not reviewed |
| `00130420` | entity_actor_yaw_turn_sign | 0 | inherited from the handover, not reviewed |
| `001304C8` | entity_actor_yaw_turn_step | 0 | inherited from the handover, not reviewed |
| `00130590` | entity_calc_pitch_yaw_angles | 0 | inherited from the handover, not reviewed |
| `00130628` | entity_ctrl_calc_aim_angles | 0 | inherited from the handover, not reviewed |
| `001306C0` | entity_ctrl_dist_3d_to_target | 0 | inherited from the handover, not reviewed |
| `001306E8` | entity_ctrl_abs_height_diff_ref | 0 | inherited from the handover, not reviewed |
| `00130758` | entity_ctrl_dist_xz_to_target | 0 | inherited from the handover, not reviewed |
| `00130780` | entity_ctrl_get_target_band | 0 | inherited from the handover, not reviewed |
| `001307A0` | entity_dir_xz_from_player | 0 | inherited from the handover, not reviewed |
| `001307E0` | entity_w44_e_set_local_velocity | 0 | inherited from the handover, not reviewed |
| `00130848` | entity_w44_e_set_forward_velocity | 0 | inherited from the handover, not reviewed |
| `001308B8` | entity_w44_e_set_strafe_velocity | 0 | inherited from the handover, not reviewed |
| `00130930` | entity_w45_e_dir_to_angles | 0 | inherited from the handover, not reviewed |
| `001309C0` | entity_w45_e_dir_to_wrapped_angles | 0 | inherited from the handover, not reviewed |
| `00130A88` | entity_w31_d_move_local_velocity | 0 | inherited from the handover, not reviewed |
| `00130AD0` | entity_w31_d_move_forward_xz_velocity | 0 | inherited from the handover, not reviewed |
| `00130B18` | entity_w31_d_move_strafe_xz_velocity | 0 | inherited from the handover, not reviewed |
| `00130B60` | entity_w31_d_scale_velocity_and_move | 0 | inherited from the handover, not reviewed |
| `00130BF8` | entity_w31_d_scale_xz_velocity_and_move | 0 | inherited from the handover, not reviewed |
| `00130C80` | entity_w31_d_abs_turn_toward_pos | 0 | inherited from the handover, not reviewed |
| `00130CE0` | entity_w31_d_turn_toward_target | 0 | inherited from the handover, not reviewed |
| `00130D00` | entity_w31_d_abs_turn_toward_target | 0 | inherited from the handover, not reviewed |
| `00130D68` | Actor_AimBoneAtTarget | 2 | copies the controller target position, raises it by height and turns bone_idx (relative to parent_idx) toward it with entity_aim_bone_euler at the given per-axis rates |
| `00130DF0` | entity_w31_d_build_aim_basis | 0 | inherited from the handover, not reviewed |
| `00130F50` | entity_w31_d_wrap_and_clamp_angle | 0 | inherited from the handover, not reviewed |
| `00130FE0` | entity_w31_d_call_step_handler | 0 | inherited from the handover, not reviewed |
| `00131000` | entity_w31_d_queue_step_handler | 0 | inherited from the handover, not reviewed |
| `00131020` | entity_w31_d_pick_step_handler | 0 | inherited from the handover, not reviewed |
| `00131088` | entity_w31_d_get_step_handler | 0 | inherited from the handover, not reviewed |
| `00131090` | entity_w41_b_pick_band_value | 0 | inherited from the handover, not reviewed |
| `00131140` | entity_w41_b_set_band_step_handler | 0 | inherited from the handover, not reviewed |
| `00131208` | entity_w41_b_call_band_handler | 0 | inherited from the handover, not reviewed |
| `001312D0` | entity_w41_b_change_band_step_handler | 0 | inherited from the handover, not reviewed |
| `001313A8` | Actor_FindRoot | 3 | Returns NULL for NULL, otherwise follows ctrl->parent until an actor without a parent and returns that actor |
| `001313F0` | entity_w41_b_is_at_or_above_max_height | 0 | inherited from the handover, not reviewed |
| `00131418` | entity_w41_b_get_entity_id | 0 | inherited from the handover, not reviewed |
| `00131430` | entity_w41_b_has_entity_id | 0 | inherited from the handover, not reviewed |
| `00131448` | entity_act_d_get_parent_id | 0 | inherited from the handover, not reviewed |
| `00131470` | entity_act_d_has_parent_id | 0 | inherited from the handover, not reviewed |
| `00131498` | entity_act_d_rand_percent | 0 | inherited from the handover, not reviewed |
| `001314C8` | entity_act_d_sin_quarter_turn | 0 | inherited from the handover, not reviewed |
| `00131508` | entity_act_d_sin_half_turn | 0 | inherited from the handover, not reviewed |
| `00131548` | entity_act_d_abs_angle_diff | 0 | inherited from the handover, not reviewed |
| `001315A8` | entity_act_d_abs_turn_step | 0 | inherited from the handover, not reviewed |
| `00131608` | entity_act_d_wrap_angle_add | 0 | inherited from the handover, not reviewed |
| `00131678` | entity_act_d_set_mode | 0 | inherited from the handover, not reviewed |
| `00131688` | entity_act_d_is_past_anim_end | 0 | inherited from the handover, not reviewed |
| `001316A8` | Actor_InitStageControllers | 3 | Stage reset passes the controller and model arrays here to apply saved spawn flags, link parents and children, and dispatch the initial step of each enabled slot. |
| `001318A0` | entity_act_d_find_first_child | 0 | inherited from the handover, not reviewed |
| `001318D8` | Actor_AttachChild | 2 | appends child to the end of the parent child/sibling chain unless it is already there (as a node or a node child); entity_w49_c_init_controllers links each controller to its parent with it |
| `00131930` | Actor_InitCtrl | 3 | binds the controller to its model, resets the bone animation state, clears the handlers and queues the entity id start step |
| `00131D40` | Actor_Update | 2 | per-frame controller update: spell mark countdown, death (on_damage) and hit (on_hit_a/b) dispatch, step_timer++, runs actor_step_modes[step_mode], wraps the model rotation to -pi..pi and calls on_update |
| `00132020` | entity_w43_j_run_step_and_check_changed | 0 | inherited from the handover, not reviewed |
| `00132060` | entity_w43_j_tick_wait_timer | 0 | inherited from the handover, not reviewed |
| `001320A8` | entity_w43_j_noop_a | 0 | inherited from the handover, not reviewed |
| `001320B0` | entity_w43_j_noop_b | 0 | inherited from the handover, not reviewed |
| `001320B8` | Actor_DispatchStatusEffects | 3 | The spell damage path passes the applied status bits here to reset the target on bit 4 and notify the registered controller callback. |
| `00132108` | entity_act_e_init_targets | 0 | inherited from the handover, not reviewed |
| `001321D8` | entity_act_e_dispatch_actor_action | 0 | inherited from the handover, not reviewed |
| `001321E8` | entity_act_e_deactivate | 0 | inherited from the handover, not reviewed |
| `00132200` | entity_w48_i_init_debug_mode | 0 | inherited from the handover, not reviewed |
| `00132268` | entity_act_e_init_health | 0 | inherited from the handover, not reviewed |
| `00132278` | ActorDebug_RunMenu | 2 | steps a cursor over the five-line actor_debug_menu table with the debug pad and starts the chosen line step handler on confirm |
| `00132340` | entity_act_e_debug_motion_stub | 0 | inherited from the handover, not reviewed |
| `00132348` | entity_act_e_debug_sound_test | 0 | inherited from the handover, not reviewed |
| `00132480` | entity_act_e_debug_transform_tuner | 0 | inherited from the handover, not reviewed |
| `001325E8` | ActorDebug_PlaceAtCamera | 2 | keeps the actor at a debug-pad adjustable offset (default 500 ahead) from the camera, rotated by the camera yaw, at eye height; returns to ActorDebug_RunMenu on confirm |
| `00132890` | ActorDebug_OnWeaponHit | 3 | After resynchronising peers the weapon hit handler queues ActorDebug_PlaceAtCamera. |
| `001328D8` | entity_act_e_debug_enter_menu | 0 | inherited from the handover, not reviewed |
| `00132938` | Actor_ResyncPeers | 2 | switches every other active actor slot with the same entity_id whose step handler is not entity_act_e_init_health to the entity_act_e_sync_entity_id step, then returns 1; the debug enter callbacks call it before changing mode |
| `001329F0` | entity_act_e_sync_entity_id | 0 | inherited from the handover, not reviewed |
| `00132CA0` | DebugMode_Update | 2 | on_update installed by entity_w48_i_init_debug_mode; keeps health at 30000 each frame, then runs the step handler |
| `00132CC0` | entity_act_f_setup_callbacks | 0 | inherited from the handover, not reviewed |
| `00132CF8` | entity_w42_h_select_band_action | 0 | inherited from the handover, not reviewed |
| `00132E80` | entity_act_f_idle_turn | 0 | inherited from the handover, not reviewed |
| `00132F80` | entity_act_f_select_next | 0 | inherited from the handover, not reviewed |
| `00133098` | entity_act_f_strafe_circle | 0 | inherited from the handover, not reviewed |
| `00133290` | entity_act_f_dash_attack | 0 | inherited from the handover, not reviewed |
| `00133458` | ActorCombat_LeapAttack | 2 | gives up if the target is 150 below, winds up with anim 9, entity_act_f_launch_jump + sfx 3, hits while airborne (frames 30-999) under gravity, lands with anim 13 and re-picks |
| `00133648` | entity_act_f_launch_jump | 0 | inherited from the handover, not reviewed |
| `001336D8` | entity_act_f_on_hit_a | 0 | inherited from the handover, not reviewed |
| `001336E0` | entity_act_f_on_hit_bc | 0 | inherited from the handover, not reviewed |
| `00133750` | entity_act_f_retreat | 0 | inherited from the handover, not reviewed |
| `00133868` | entity_act_f_jump_arc | 0 | inherited from the handover, not reviewed |
| `001339F8` | entity_act_f_init_wings | 0 | inherited from the handover, not reviewed |
| `00133A60` | WingFlyer_FlyStep | 2 | the step entity_act_f_init_wings queues: rests, then flies 400 units along a yaw toward the target or a random turn, easing over 60 frames, and flaps wing bones 20 to 23 |
| `00133F28` | entity_w44_e_death_fall | 0 | inherited from the handover, not reviewed |
| `00134070` | player_motion_idle_blend | 0 | inherited from the handover, not reviewed |
| `00134088` | player_idle_enter | 0 | inherited from the handover, not reviewed |
| `00134090` | player_idle_wait | 0 | inherited from the handover, not reviewed |
| `00134160` | entity_w46_b_idle_effect_step | 0 | inherited from the handover, not reviewed |
| `00134298` | player_idle_reset | 0 | inherited from the handover, not reviewed |
| `001342C8` | player_check_reset | 0 | inherited from the handover, not reviewed |
| `00134310` | player_check_idle_state | 0 | inherited from the handover, not reviewed |
| `00134358` | entity_w46_b_turn_bone_aim | 0 | inherited from the handover, not reviewed |
| `001343E8` | player_init_alert | 0 | inherited from the handover, not reviewed |
| `00134460` | entity_w46_b_is_parent_alert_type | 0 | inherited from the handover, not reviewed |
| `00134480` | player_alert_noop | 0 | inherited from the handover, not reviewed |
| `00134488` | Player_AlertParentNearby | 2 | when the target, or failing that another living actor, is within 150 XZ and 1 unit of height, passes its position to player_alert_parent |
| `00134618` | player_alert_parent | 0 | inherited from the handover, not reviewed |
| `00134690` | player_enable_hit_handler | 0 | inherited from the handover, not reviewed |
| `001346D0` | player_record_hit | 0 | inherited from the handover, not reviewed |
| `00134718` | entity_w46_b_on_hit_reset_hp | 0 | inherited from the handover, not reviewed |
| `00134730` | player_enter_debug_move | 0 | inherited from the handover, not reviewed |
| `00134790` | Player_DebugMove | 2 | debug-pad free move: steps the actor 50 units forward/back/sideways/up/down and turns it by one degree per button, saves its position to anchor_pos and restores it on a button press; player_enter_debug_move starts it |
| `001348B8` | player_init_combat | 0 | inherited from the handover, not reviewed |
| `00134958` | entity_w46_b_combat_wander | 0 | inherited from the handover, not reviewed |
| `00134B60` | player_find_alert_node | 0 | inherited from the handover, not reviewed |
| `00134BB0` | ActorCombat_SwingAttack | 2 | turns to the target for 20 frames, blends anim 11 on both channels, sfx 2 at frame 60, one hit in frames 50-70, then face target or re-pick by band; may break off to entity_w48_i_player_alert_blend |
| `00134DB0` | entity_w37_e_combat_advance | 0 | inherited from the handover, not reviewed |
| `00134F70` | entity_w46_b_combat_attack_step | 0 | inherited from the handover, not reviewed |
| `00135158` | entity_w37_e_recover_push | 0 | inherited from the handover, not reviewed |
| `001352B8` | player_combat_alert_turn | 0 | inherited from the handover, not reviewed |
| `00135378` | entity_w46_b_combat_face_target | 0 | inherited from the handover, not reviewed |
| `00135540` | player_combat_pause | 0 | inherited from the handover, not reviewed |
| `00135570` | player_combat_check_reset | 0 | inherited from the handover, not reviewed |
| `001355B8` | player_combat_on_event | 0 | inherited from the handover, not reviewed |
| `00135610` | entity_w48_i_player_alert_blend | 0 | inherited from the handover, not reviewed |
| `001356B0` | entity_w48_i_player_alert_push | 0 | inherited from the handover, not reviewed |
| `00135740` | Actor_ResolveWeaponPush | 3 | Uses the difference between two successive weapon endpoints to push a tracking actor and suppresses damage during the response. |
| `00135810` | model_combat_can_attack | 0 | inherited from the handover, not reviewed |
| `00135900` | model_combat_apply_push | 0 | inherited from the handover, not reviewed |
| `00135958` | model_combat_step_push | 0 | inherited from the handover, not reviewed |
| `001359C0` | ModelCombat_Init | 2 | installs the model_combat callbacks (pause, update_a/b, on_hit, evade_check), sight range 5000 squared and push scale 0.4, sets bone channel mask 2 on bones 3-15 and queues model_combat_idle |
| `00135A50` | model_combat_idle | 0 | inherited from the handover, not reviewed |
| `00135AA8` | model_combat_turn_to_attack | 0 | inherited from the handover, not reviewed |
| `00135AF0` | model_combat_wait_attack | 0 | inherited from the handover, not reviewed |
| `00135B88` | model_combat_decide_near | 0 | inherited from the handover, not reviewed |
| `00135C50` | model_combat_decide_mid | 0 | inherited from the handover, not reviewed |
| `00135D08` | model_combat_decide_far | 0 | inherited from the handover, not reviewed |
| `00135DC0` | model_combat_approach | 0 | inherited from the handover, not reviewed |
| `00135FE0` | model_combat_dodge_back | 0 | inherited from the handover, not reviewed |
| `00136058` | model_combat_dodge_right | 0 | inherited from the handover, not reviewed |
| `001360A0` | model_combat_dodge_left | 0 | inherited from the handover, not reviewed |
| `001360E8` | model_combat_lunge | 0 | inherited from the handover, not reviewed |
| `001361B0` | model_w48_d_charge_attack | 0 | inherited from the handover, not reviewed |
| `001363C0` | model_combat_slash | 0 | inherited from the handover, not reviewed |
| `001365A0` | model_combat_combo_slash | 0 | inherited from the handover, not reviewed |
| `00136760` | ModelCombat_CastAimedSpell | 2 | turns to the target, plays anim 10, spawns aimed spell 0x83 from bone 10 at frame 26, back to model_combat_idle when the anim ends |
| `001368A0` | model_combat_pause | 0 | inherited from the handover, not reviewed |
| `001368D8` | model_combat_update_a | 0 | inherited from the handover, not reviewed |
| `00136920` | model_combat_update_b | 0 | inherited from the handover, not reviewed |
| `00136968` | model_combat_on_hit | 0 | inherited from the handover, not reviewed |
| `00136B18` | model_combat_evade_check | 0 | inherited from the handover, not reviewed |
| `00136D10` | model_combat_play_idle | 0 | inherited from the handover, not reviewed |
| `00136D88` | ModelCombat_TriggerArenaEffects | 2 | while channel 0 plays animation 1 it calls model_combat_arena_push for bone 21 at its frame 10 and for bone 18 at its frame 40 (bone effect inside the arena, sound either way); model_combat_pause calls it each frame |
| `00136E18` | model_combat_arena_push | 0 | inherited from the handover, not reviewed |
| `00136EC0` | model_behav_arena_effect | 0 | inherited from the handover, not reviewed |
| `00136F50` | model_w48_d_can_dodge_or_turn | 0 | inherited from the handover, not reviewed |
| `00137028` | ModelCombat_DodgeJump | 2 | records the start position, takes the velocity and gravity of the given CombatDodge, plays its jump animation while moving and falling until the ground step lands (arena effect), then its landing animation and returns 1 when done; model_combat_dodge_back/right/left call it with their records |
| `001371C0` | model_behav_try_dodge | 0 | inherited from the handover, not reviewed |
| `001372E8` | model_behav_can_dodge_dir | 0 | inherited from the handover, not reviewed |
| `001373E0` | Stalker_Init | 2 | sets the stalker update and damage callbacks (model_behav_stalk_update, model_behav_stalk_on_damage), push scale 0.2 and queues the stalker idle step |
| `00137428` | Stalker_Idle | 2 | stops, loops anim 0, turns to the target and picks the next step by distance band (Stalker_MeleeAttack, approach, wait, retreat); the step Stalker_Init queues |
| `001374C8` | Stalker_MeleeAttack | 2 | plays attack animation 9 once, its swing sound at frame 35 and applies one hit between frames 30 and 85 (hit_flag), then hands over to the distance-band step handlers |
| `001375E8` | model_behav_stalk_approach | 0 | inherited from the handover, not reviewed |
| `00137658` | model_behav_stalk_wait | 0 | inherited from the handover, not reviewed |
| `00137750` | model_behav_stalk_retreat | 0 | inherited from the handover, not reviewed |
| `001377C8` | model_behav_stalk_attack | 0 | inherited from the handover, not reviewed |
| `00137878` | model_behav_stalk_on_damage | 0 | inherited from the handover, not reviewed |
| `001378D0` | model_behav_stalk_update | 0 | inherited from the handover, not reviewed |
| `001378D8` | Stalker_KeepDistance | 2 | turns toward the target, damps the move speed when it points the wrong way, accelerates away (to -3) inside target_dist and toward (to 4) outside it, and moves forward; the stalker steps call it with their range thresholds and 210 |
| `001379A0` | Sentinel_Init | 2 | installs the sentinel callbacks (model_behav_sentinel_update, _clear_beam, _on_damage, _on_death, model_w46_i_sentinel_on_alert), clears its beam and work state and queues model_behav_sentinel_idle |
| `00137A10` | model_behav_sentinel_idle | 0 | inherited from the handover, not reviewed |
| `00137CE0` | Sentinel_TurnAndHop | 2 | Queued by the sentinel idle and dash start with a target yaw; eases rot[1] to it with turn anims 10-13, then hops sideways (anims 8/9, alternating turn_side) and picks melee, beam or dash by the target band. |
| `001381D0` | Sentinel_MeleeStrike | 2 | plays sfx 1 and anim 16, in close range plays sfx 0 and applies a hit while bone 3 is in frames 30-43, then back to model_behav_sentinel_idle |
| `00138370` | model_w46_i_sentinel_beam | 0 | inherited from the handover, not reviewed |
| `00138540` | model_behav_sentinel_update | 0 | inherited from the handover, not reviewed |
| `001385E8` | model_behav_sentinel_clear_beam | 0 | inherited from the handover, not reviewed |
| `001385F8` | model_behav_sentinel_on_damage | 0 | inherited from the handover, not reviewed |
| `00138690` | model_w46_i_sentinel_on_alert | 0 | inherited from the handover, not reviewed |
| `001386A0` | model_behav_sentinel_on_death | 0 | inherited from the handover, not reviewed |
| `001386E8` | model_behav_calc_beam_origin | 0 | inherited from the handover, not reviewed |
| `00138780` | model_behav_update_beam_pos | 0 | inherited from the handover, not reviewed |
| `001387A0` | model_behav_get_beam_alpha | 0 | inherited from the handover, not reviewed |
| `001387C0` | model_w46_i_sentinel_set_beam_alpha | 0 | inherited from the handover, not reviewed |
| `00138800` | model_behav_step_wing_flap | 0 | inherited from the handover, not reviewed |
| `00138860` | model_w41_d_sentinel_start_dash | 0 | inherited from the handover, not reviewed |
| `001388E8` | model_w41_d_init_biped | 0 | inherited from the handover, not reviewed |
| `001389B8` | model_w41_d_idle_or_approach | 0 | inherited from the handover, not reviewed |
| `00138A20` | model_w41_d_patrol | 0 | inherited from the handover, not reviewed |
| `00138BE0` | model_w28_f_walk_approach | 0 | inherited from the handover, not reviewed |
| `00138CB0` | model_w28_f_turn_to_target | 0 | inherited from the handover, not reviewed |
| `00138D50` | model_w28_f_melee_attack | 0 | inherited from the handover, not reviewed |
| `00138E90` | model_w28_f_leap_attack | 0 | inherited from the handover, not reviewed |
| `00139050` | model_w28_f_on_damage | 0 | inherited from the handover, not reviewed |
| `001390E8` | model_w28_f_on_alert | 0 | inherited from the handover, not reviewed |
| `001390F8` | model_w28_f_on_death | 0 | inherited from the handover, not reviewed |
| `00139148` | model_w28_f_sub_nop | 0 | inherited from the handover, not reviewed |
| `00139150` | model_w28_f_sub_blend_idle | 0 | inherited from the handover, not reviewed |
| `00139170` | model_w28_f_sub_watch_target | 0 | inherited from the handover, not reviewed |
| `001392A8` | model_w28_f_sub_roar_attack | 0 | inherited from the handover, not reviewed |
| `00139450` | model_w28_f_sub_damage_idle | 0 | inherited from the handover, not reviewed |
| `00139488` | model_w28_f_on_update | 0 | inherited from the handover, not reviewed |
| `00139560` | model_w28_f_face_target | 0 | inherited from the handover, not reviewed |
| `00139608` | model_w28_f_step_idle_anim | 0 | inherited from the handover, not reviewed |
| `00139640` | model_w28_f_reset_walk | 0 | inherited from the handover, not reviewed |
| `00139650` | model_w28_f_step_walk_cycle | 0 | inherited from the handover, not reviewed |
| `001397D0` | model_w32_a_reset_turn | 0 | inherited from the handover, not reviewed |
| `001397E0` | model_w32_a_step_turn_cycle | 0 | inherited from the handover, not reviewed |
| `001399B8` | model_w32_a_calc_clamped_turn_yaw | 0 | inherited from the handover, not reviewed |
| `00139A70` | model_w32_a_aim_head | 0 | inherited from the handover, not reviewed |
| `00139AD0` | model_w32_a_aim_jaw | 0 | inherited from the handover, not reviewed |
| `00139AF8` | model_w32_a_get_target_band_and_aim | 0 | inherited from the handover, not reviewed |
| `00139B38` | model_w43_h_queue_band_step_handler | 0 | inherited from the handover, not reviewed |
| `00139C28` | model_w32_a_play_step_sfx_on_frames | 0 | inherited from the handover, not reviewed |
| `00139C98` | model_w32_a_set_sub_handler | 0 | inherited from the handover, not reviewed |
| `00139CA8` | model_act_a_init_handlers | 0 | inherited from the handover, not reviewed |
| `00139D10` | model_act_a_idle_anim | 0 | inherited from the handover, not reviewed |
| `00139D28` | model_act_a_patrol_turn | 0 | inherited from the handover, not reviewed |
| `00139E70` | model_act_a_check_alert | 0 | inherited from the handover, not reviewed |
| `00139EE0` | model_w43_e_approach_step | 0 | inherited from the handover, not reviewed |
| `0013A050` | ModelAct_FaceTarget | 2 | re-picks by band (attack/approach/patrol turn); otherwise plays the turn anim and, when the target is 10 degrees or more off, turns the yaw over 40 frames with anim 9 (entity_lerp_actor_yaw) |
| `0013A1A0` | model_act_a_attack_step | 0 | inherited from the handover, not reviewed |
| `0013A2C0` | model_act_a_on_update | 0 | inherited from the handover, not reviewed |
| `0013A2C8` | model_act_a_on_damage | 0 | inherited from the handover, not reviewed |
| `0013A310` | model_act_a_on_alert | 0 | inherited from the handover, not reviewed |
| `0013A368` | model_act_a_on_death | 0 | inherited from the handover, not reviewed |
| `0013A3B8` | model_act_a_step_turn_anim | 0 | inherited from the handover, not reviewed |
| `0013A410` | model_act_a_init_flyer | 0 | inherited from the handover, not reviewed |
| `0013A490` | Flyer_Circle | 2 | winged flyer hover step: aims at a point 500 units out from the target, turns toward it at a capped turn rate (or eases the rate down inside the anchor range), banks, moves via model_act_a_flyer_move, and after 0x3D frames in band 3 facing the target within 45 deg queues Flyer_Descend |
| `0013A888` | model_act_a_flyer_move | 0 | inherited from the handover, not reviewed |
| `0013AA28` | Flyer_Descend | 2 | winged flyer step queued by func_0013A490: plays anims 9-0xA, sinks with a downward speed of at least 1.2 until it reaches its ground height (work 0x54), then sets handlers a and hovers (anim 0xB, collision_w41_f_flyer_hover_step); states 6/7 are pad-driven debug hooks |
| `0013AD40` | collision_w41_f_flyer_hover_step | 0 | inherited from the handover, not reviewed |
| `0013AEA0` | collision_w39_h_wing_attack | 0 | inherited from the handover, not reviewed |
| `0013AFC8` | Flyer_DiveDrop | 2 | plays dive anim 0xE then 0xF, drops the flyer 124 units with a falling speed that grows each frame while it moves forward at a capped speed, then queues the flyer hover step func_0013A490 |
| `0013B170` | collision_w39_h_flyer_update | 0 | inherited from the handover, not reviewed |
| `0013B218` | script_behav_hit_return_a | 0 | inherited from the handover, not reviewed |
| `0013B260` | script_behav_burst_run | 0 | inherited from the handover, not reviewed |
| `0013B268` | script_behav_hit_return_b | 0 | inherited from the handover, not reviewed |
| `0013B2B0` | collision_w47_g_flyer_fall_step | 0 | inherited from the handover, not reviewed |
| `0013B370` | script_behav_set_handlers_a | 0 | inherited from the handover, not reviewed |
| `0013B3A0` | script_behav_set_handlers_b | 0 | inherited from the handover, not reviewed |
| `0013B3D0` | script_behav_set_anchor_range | 0 | inherited from the handover, not reviewed |
| `0013B3F0` | script_behav_is_within_anchor | 0 | inherited from the handover, not reviewed |
| `0013B438` | collision_w47_g_steer_from_front_peer | 0 | inherited from the handover, not reviewed |
| `0013B5B0` | script_behav_find_front_peer | 0 | inherited from the handover, not reviewed |
| `0013B700` | script_behav_init_action_timer | 0 | inherited from the handover, not reviewed |
| `0013B748` | script_behav_init_guard | 0 | inherited from the handover, not reviewed |
| `0013B7E0` | script_behav_guard_idle_enter | 0 | inherited from the handover, not reviewed |
| `0013B840` | script_behav_guard_patrol | 0 | inherited from the handover, not reviewed |
| `0013BA50` | script_behav_guard_alert | 0 | inherited from the handover, not reviewed |
| `0013BBC8` | script_behav_guard_attack | 0 | inherited from the handover, not reviewed |
| `0013BD28` | script_behav_guard_attack_end | 0 | inherited from the handover, not reviewed |
| `0013BD90` | Guard_ShieldTurn | 1 | guard step queued by script_behav_guard_*: raises the shield (anim 9, sfx 3 at frame 0x11, attacks if the target is still close), turns toward a point ahead of the moving target (lerp when over 15 deg), lowers the shield, then sets the patrol speed scale from how far the target moved and returns to script_behav_guard_patrol |
| `0013C258` | script_behav_guard_turn_wait | 0 | inherited from the handover, not reviewed |
| `0013C318` | script_behav_guard_update | 0 | inherited from the handover, not reviewed |
| `0013C320` | script_behav_guard_on_hit | 0 | inherited from the handover, not reviewed |
| `0013C390` | script_behav_guard_on_damage | 0 | inherited from the handover, not reviewed |
| `0013C3E8` | script_behav_guard_reset_anim | 0 | inherited from the handover, not reviewed |
| `0013C438` | script_behav_set_shield_flag | 0 | inherited from the handover, not reviewed |
| `0013C450` | script_behav_is_shield_up | 0 | inherited from the handover, not reviewed |
| `0013C468` | script_behav_drop_shield | 0 | inherited from the handover, not reviewed |
| `0013C4E0` | script_behav_drop_shield_zero | 0 | inherited from the handover, not reviewed |
| `0013C510` | PatrolBoss_Init | 3 | The start table points entity 0x0E here to install its movement and combat callbacks, configure the model and queue the idle action. |
| `0013C658` | PatrolBoss_SelectIdleAction | 3 | It chooses the strike or alert action from the target band and requests advance when neither is selected. |
| `0013C6D8` | PatrolBoss_SelectAlertAction | 3 | It requests charge movement and selects a strike, a continued alert animation or patrol according to the target band. |
| `0013C750` | PatrolBoss_Strike | 3 | It plays the close attack animation, checks target range and marks the first successful hit in the strike. |
| `0013C9A8` | PatrolBoss_Patrol | 3 | It requests the charge mode, selects strike or alert by distance band and queues idle after 600 frames without a transition. |
| `0013CA60` | PatrolBoss_StartAttack | 3 | It plays the attack sound and animation before setting the active flag and queuing attack recovery. |
| `0013CAE8` | PatrolBoss_RecoverFromAttack | 3 | It counts eleven recovery frames, clears the attack flag and queues the alert action. |
| `0013CB60` | PatrolBoss_UpdateMovement | 3 | It advances the movement timer, dispatches modes zero through two, updates head aim and steps the two masked animation channels. |
| `0013CC20` | Boss_PatrolOnWeaponHit | 3 | The installed weapon hit callback queues the boss patrol when the current step is idle. |
| `0013CC68` | PatrolBoss_HandleAlert | 3 | The alert callback can restart recovery or queue an attack when the current step is alert and the band is at least two. |
| `0013CCE8` | PatrolBoss_CheckGuard | 3 | The guard callback tests the attack flag and the direction of the incoming spell against the model forward vector. |
| `0013CD68` | PatrolBoss_ReactToHit | 3 | The hit callback clears the attack flag, tests the push response and restores the saved position. |
| `0013CDD0` | PatrolBoss_InterruptIdle | 3 | The damage callback cancels an active attack and switches the idle action to patrol with a sound. |
| `0013CE28` | PatrolBoss_Die | 2 | on_damage step of the collision_w47_i boss: waits for its active flag to clear, plays the death animation and sound, deactivates 60 frames after the animation ends |
| `0013CF78` | PatrolBoss_Advance | 3 | PatrolBoss_UpdateMovement selects this for mode zero and it advances for up to 46 frames, waits for the channel animation to end and installs a requested mode. |
| `0013D068` | PatrolBoss_WaitForModeChange | 3 | The patrol update selects this handler in mode one. It installs the requested mode and resets both timers only when the request changes. |
| `0013D378` | PatrolBoss_UpdateHeadAim | 3 | It eases bone four toward the clamped target yaw except during the idle action. |
| `0013D440` | PatrolBoss_SetPartChannels | 3 | It assigns the part flag and animation channel mask for the patrol model and its linked part. |
| `0013D480` | PatrolBoss_RequestMode | 3 | It writes the requested movement mode that the three patrol boss mode steps compare with their own mode before switching. |
| `0013D488` | PatrolBoss_SetMode | 3 | It installs the active movement mode selected by PatrolBoss_UpdateMovement and resets the movement phase and timer. |
| `0013D498` | PatrolBoss_GetMovementAnimation | 3 | It reads the animation ID on channel one used by both movement animation selectors. |
| `0013D4A8` | PatrolBoss_IsMovementAnimationFinished | 3 | It tests whether the model has finished the current channel one animation used by the movement and spin steps. |
| `0013D4D0` | PatrolBoss_PlayChargeAnimation | 3 | The charge step calls it to select animation eight, nine or ten from the current channel one animation and play it. |
| `0013D550` | PatrolBoss_PlayAdvanceAnimation | 3 | The advance step calls it to select animation zero, eleven or twelve from the current channel one animation and play it. |
| `0013D5D0` | collision_w31_f_init_ctrl | 0 | inherited from the handover, not reviewed |
| `0013D688` | collision_w47_i_part_idle | 0 | inherited from the handover, not reviewed |
| `0013D7A8` | collision_w31_f_step_update | 0 | inherited from the handover, not reviewed |
| `0013D7D8` | collision_w31_f_on_hit | 0 | inherited from the handover, not reviewed |
| `0013D820` | collision_w31_f_on_damage | 0 | inherited from the handover, not reviewed |
| `0013D828` | collision_w31_f_reset_motion_timers | 0 | inherited from the handover, not reviewed |
| `0013D838` | PartSpin_Step | 2 | ramps ctrl velocity z to a cap over 18 frames, then decays it until the channel anim ends, advancing the spin angle each frame; returns 1 when the spin is done (collision_w47_i_part_idle waits on it) |
| `0013D9D0` | PartSpin_PlaceOnCircle | 2 | wraps the spin phase by its period, places the actor on a circle of the work radius around anchor_pos with cosf/sinf, sets its yaw and the yaw of stage prop 46 |
| `0013DBC0` | PatrolFlyer_Init | 1 | AI kind 15 init (kind init table): wing-flap flyer callbacks, home yaw from the actor, default clip and engage ranges, deactivates when the parent is dead, else queues its hover step around the anchor |
| `0013DCF0` | PatrolFlyer_Hover | 2 | PatrolFlyer step: drifts randomly around its anchor (effect_set_origin at the start), keeping off the nearest peer; when collision_w36_b_should_engage_target fires it waits 1-120 frames and queues PatrolFlyer_Engage |
| `0013DEE8` | collision_w36_b_should_engage_target | 0 | inherited from the handover, not reviewed |
| `0013DF90` | PatrolFlyer_Engage | 1 | PatrolFlyer step queued by its hover step when it engages: strafes around the target (PatrolFlyer_PickStrafeSpeed), queues collision_w47_h_flyer_attack when close in height, returns to the hover step after a random 120-240 frames in range |
| `0013E2F0` | PatrolFlyer_PickStrafeSpeed | 2 | returns the given speed signed toward the side of the target; within 15 degrees of it the sign follows the nearest peer velocity or the own velocity instead |
| `0013E410` | collision_w47_h_flyer_attack | 0 | inherited from the handover, not reviewed |
| `0013E678` | collision_act_a_wing_flap_update | 0 | inherited from the handover, not reviewed |
| `0013E758` | collision_act_a_free_voice | 0 | inherited from the handover, not reviewed |
| `0013E760` | collision_w47_h_fall_and_deactivate | 0 | inherited from the handover, not reviewed |
| `0013E818` | collision_act_a_alloc_voice | 0 | inherited from the handover, not reviewed |
| `0013E838` | collision_w47_h_all_parts_clear | 0 | inherited from the handover, not reviewed |
| `0013E8C8` | collision_act_a_sync_spawn_pos | 0 | inherited from the handover, not reviewed |
| `0013E928` | collision_act_a_has_active_track | 0 | inherited from the handover, not reviewed |
| `0013E990` | collision_act_a_steer_approach | 0 | inherited from the handover, not reviewed |
| `0013EB28` | HoverFlyer_Init | 1 | AI kind 16 init (kind init table): sets the wing-flap update, fall and push-recover callbacks and queues the hover step that holds the flyer near its target height |
| `0013EBA8` | HoverFlyer_TrackTarget | 2 | HoverFlyer_Init schedules this handler to track the target height, sidestep according to yaw and attack when in range. |
| `0013EE58` | collision_act_a_attack | 0 | inherited from the handover, not reviewed |
| `0013EFF8` | collision_act_a_push_recover | 0 | inherited from the handover, not reviewed |
| `0013F068` | collision_w37_a_fall_step | 0 | inherited from the handover, not reviewed |
| `0013F128` | collision_w37_a_wing_flap_update | 0 | inherited from the handover, not reviewed |
| `0013F258` | collision_w37_a_free_voice | 0 | inherited from the handover, not reviewed |
| `0013F260` | collision_w37_a_alloc_voice | 0 | inherited from the handover, not reviewed |
| `0013F280` | collision_w37_a_stop_voice | 0 | inherited from the handover, not reviewed |
| `0013F288` | collision_w37_a_ease_wing_rot | 0 | inherited from the handover, not reviewed |
| `0013F2D8` | collision_w37_a_set_wings_active | 0 | inherited from the handover, not reviewed |
| `0013F318` | collision_w37_a_init_serpent | 0 | inherited from the handover, not reviewed |
| `0013F360` | collision_act_b_idle_nop | 0 | inherited from the handover, not reviewed |
| `0013F368` | collision_act_b_on_die | 0 | inherited from the handover, not reviewed |
| `0013F3A0` | collision_act_b_on_hit | 0 | inherited from the handover, not reviewed |
| `0013F3B0` | collision_w47_b_serpent_fall_step | 0 | inherited from the handover, not reviewed |
| `0013F468` | collision_act_b_sync_parent_flag | 0 | inherited from the handover, not reviewed |
| `0013F4C0` | PartBoss_Init | 1 | AI kind 19 init (kind init table): marks bones 17-24 as not animated, sets a part flag and installs the multi-part boss callbacks (collision_act_b_boss_*) before queueing the boss idle step |
| `0013F580` | collision_act_b_boss_idle | 0 | inherited from the handover, not reviewed |
| `0013F748` | collision_act_b_boss_attack | 0 | inherited from the handover, not reviewed |
| `0013FA88` | collision_act_b_boss_release | 0 | inherited from the handover, not reviewed |
| `0013FAC8` | BossPart_SyncStatusEffects | 3 | For the linked 0x13 and 0x20 actors it synchronises five status timers and the spell marks, and resets the other target on event bit 4. |
| `0013FBB8` | BossPart_SyncStatusTimer | 3 | It copies the longer of two remaining durations into the shorter one at the same status index on both controllers. |
| `0013FBF8` | collision_act_b_boss_on_die | 0 | inherited from the handover, not reviewed |
| `0013FCF8` | PartBoss_Die | 2 | on_damage step of the part boss (PartBoss_Init): flags the child, lifts the head bone 23 by a decaying speed while easing its rotation to zero, then eases the tail pitch to zero and deactivates itself and its child |
| `0013FF70` | collision_act_c_ease_tail_pitch_zero | 0 | inherited from the handover, not reviewed |
| `00140098` | collision_act_c_calc_head_target | 0 | inherited from the handover, not reviewed |
| `00140160` | collision_act_c_debug_move_head | 0 | inherited from the handover, not reviewed |
| `00140250` | PartBoss_SolveNeckChain | 2 | two-pass IK on the part boss neck bones 17-23: pulls each joint toward the head target keeping its bone length, then re-aims each bone at the next joint with collision_act_c_clamp_bone_euler, wraps the angles and rebuilds the bone matrices |
| `00140698` | collision_act_c_clamp_bone_euler | 0 | inherited from the handover, not reviewed |
| `001407F0` | BossPart_SyncSpellMarks | 2 | for the paired entity ids 0x13/0x20 (boss and its part, callers pass parent or child) copies the higher spell_mark and spell_rank to the other controller |
| `00140868` | collision_w46_c_init_boss_part | 0 | inherited from the handover, not reviewed |
| `00140918` | collision_act_c_part_idle | 0 | inherited from the handover, not reviewed |
| `00140920` | collision_act_c_part_update | 0 | inherited from the handover, not reviewed |
| `00140978` | collision_act_c_part_on_hit | 0 | inherited from the handover, not reviewed |
| `00140A20` | BossPart_KillParent | 2 | on_damage callback of a boss part (collision_w46_c init): marks the parent dying, queues the parent on_damage step and deactivates the part |
| `00140A90` | player_behav_check_owner_hit | 0 | inherited from the handover, not reviewed |
| `00140AA8` | player_behav_copy_parent_bone | 0 | inherited from the handover, not reviewed |
| `00140AC0` | collision_w46_c_flyer_init | 0 | inherited from the handover, not reviewed |
| `00140B88` | player_flyer_perch_wait | 0 | inherited from the handover, not reviewed |
| `00140C18` | PerchFlyer_TakeOff | 2 | band step after player_flyer_perch_wait: sets a goal height 200 below, backs off, eases pitch and turns the yaw half a circle over 30 frames, then hands over to player_flyer_dispatch |
| `00140D00` | collision_w46_c_flyer_turn_back | 0 | inherited from the handover, not reviewed |
| `00140DD8` | player_flyer_dispatch | 0 | inherited from the handover, not reviewed |
| `00140E00` | collision_w46_c_flyer_chase | 0 | inherited from the handover, not reviewed |
| `00140F10` | player_flyer_return_anchor | 0 | inherited from the handover, not reviewed |
| `00140FB8` | player_flyer_hover_attack | 0 | inherited from the handover, not reviewed |
| `001411E8` | PerchFlyer_EvadeSpell | 2 | on_alert of the perch flyer (set in collision_w46_c_flyer_init): while perched or chasing, if a spell passes within 200 across, 100 up/down and 800 ahead (and the target is over 400 away), drops the flyer and banks it away from the spell |
| `001413B0` | player_flyer_on_hit | 0 | inherited from the handover, not reviewed |
| `00141410` | player_flyer_on_die | 0 | inherited from the handover, not reviewed |
| `001414A0` | PerchFlyer_Update | 2 | on_update of the perch flyer (collision_w46_c_flyer_init): advances the flap anim, on each wingbeat sets the flap rate and lifts or drops it toward its goal height, eases bank angle back to 0, and turns back when flying away from its anchor |
| `001416A8` | player_flyer_noop_a | 0 | inherited from the handover, not reviewed |
| `001416B0` | player_flyer_noop_b | 0 | inherited from the handover, not reviewed |
| `001416B8` | OrbStalker_Init | 2 | AI kind 21 init (kind init table): clears the orb handle, spawns the orb (map_w31_j_stalker_update_orb) and installs the player_stalker callbacks and idle step |
| `00141748` | player_stalker_idle | 0 | inherited from the handover, not reviewed |
| `001417E8` | OrbStalker_Alert | 1 | OrbStalker step: plays sound 3 and animation 15 once, then hands over to the chase step OrbStalker_StepTowardGoal or the idle step by target band |
| `001418B8` | OrbStalker_StepTowardGoal | 3 | Steers toward a point offset along the target heading, avoids nearby peers inside the goal radius and selects the next handler by band. |
| `00141E20` | player_stalker_hover_pause | 0 | inherited from the handover, not reviewed |
| `00141EE8` | OrbStalker_TurnToTarget | 2 | turns the orb stalker toward its target: picks turn anim 12/13/14 from entity_ctrl_yaw_diff_to_target (beyond 100 deg), then hands back to the spit attack/idle step band |
| `00142058` | map_w48_b_stalker_spit_attack | 0 | inherited from the handover, not reviewed |
| `00142118` | Stalker_ChaseTarget | 2 | the stalker chase step (map_w31_j_stalker_get_chase_fn returns it): loops anim 8, steers its yaw speed toward the target after 0x79 frames, pulses forward speed on anim frames 1 and 12, and leaps (map_w48_b_stalker_leap_attack) when within 30 deg and 300 units |
| `001423E0` | map_w48_b_stalker_leap_attack | 0 | inherited from the handover, not reviewed |
| `00142570` | player_stalker_calc_leap_vel | 0 | inherited from the handover, not reviewed |
| `00142600` | player_stalker_on_die_fx | 0 | inherited from the handover, not reviewed |
| `00142608` | player_stalker_on_hit | 0 | inherited from the handover, not reviewed |
| `00142668` | player_stalker_on_event | 0 | inherited from the handover, not reviewed |
| `001426D0` | player_stalker_on_die | 0 | inherited from the handover, not reviewed |
| `00142718` | map_w31_j_stalker_update | 0 | inherited from the handover, not reviewed |
| `00142770` | map_w31_j_stalker_nop | 0 | inherited from the handover, not reviewed |
| `00142778` | map_w31_j_stalker_get_chase_fn | 0 | inherited from the handover, not reviewed |
| `001427F0` | Stalker_ScaleTurnSpeed | 3 | Stalker_ChaseTarget uses it to scale the signed turn speed with a minimum magnitude converted from degrees. |
| `00142860` | map_w31_j_stalker_update_orb | 0 | inherited from the handover, not reviewed |
| `00142900` | map_w31_j_stalker_clear_orb | 0 | inherited from the handover, not reviewed |
| `00142920` | map_w31_j_sentry_init | 0 | inherited from the handover, not reviewed |
| `001429F0` | map_w31_j_sentry_action | 0 | inherited from the handover, not reviewed |
| `00142A68` | SentryScout_StrafeFire | 2 | first two band handlers of the sentry scout (map_w31_j_sentry_action, sentry_scout_*); drifts sideways against the target's facing (vel_x, clamped) and backward, fires shot 0x8B, after a burst of 3-4 shots sets sentry_scout_set_cooldown, and after 60 frames re-picks the band |
| `00142C38` | sentry_scout_idle | 0 | inherited from the handover, not reviewed |
| `00142CE0` | sentry_scout_attack_a | 0 | inherited from the handover, not reviewed |
| `00142DF0` | sentry_scout_attack_b | 0 | inherited from the handover, not reviewed |
| `00142F20` | sentry_scout_wait | 0 | inherited from the handover, not reviewed |
| `00142F88` | map_w48_b_sentry_track | 0 | inherited from the handover, not reviewed |
| `001430E0` | sentry_scout_update | 0 | inherited from the handover, not reviewed |
| `001431A0` | map_w48_b_sentry_on_hit | 0 | inherited from the handover, not reviewed |
| `00143230` | sentry_scout_on_death | 0 | inherited from the handover, not reviewed |
| `00143280` | sentry_scout_set_cooldown | 0 | inherited from the handover, not reviewed |
| `001432D8` | sentry_scout_cooldown_ready | 0 | inherited from the handover, not reviewed |
| `001432E8` | map_w48_b_sentry_fire_shot | 0 | inherited from the handover, not reviewed |
| `00143358` | Colossus_Init | 3 | Installs the colossus_* update, hit, wake and death handlers, clears the five bone effect handles bone_fx_release_all frees and queues colossus_idle_sleep. |
| `001433C0` | colossus_idle_sleep | 0 | inherited from the handover, not reviewed |
| `00143420` | colossus_walk_alert | 0 | inherited from the handover, not reviewed |
| `00143480` | Colossus_TurnToTarget | 3 | fifth band handler set by colossus_walk_alert; turns at once when the target is within 10 degrees, else plays anim 0xD and lerps the yaw toward the target over 40 frames, then back to colossus_walk_alert (same shape as Guardian_TurnToTarget) |
| `001435C8` | colossus_patrol_step | 0 | inherited from the handover, not reviewed |
| `00143710` | colossus_select_attack | 0 | inherited from the handover, not reviewed |
| `00143790` | map_w37_d_colossus_melee_attack | 0 | inherited from the handover, not reviewed |
| `00143968` | map_w37_d_colossus_beam_attack | 0 | inherited from the handover, not reviewed |
| `00143C10` | map_w37_d_colossus_hover_wait | 0 | inherited from the handover, not reviewed |
| `00143D00` | colossus_hover_track | 0 | inherited from the handover, not reviewed |
| `00143D88` | map_w47_j_colossus_slam_attack | 0 | inherited from the handover, not reviewed |
| `00143EB8` | colossus_update | 0 | inherited from the handover, not reviewed |
| `00143F10` | colossus_on_die_fx | 0 | inherited from the handover, not reviewed |
| `00143F18` | colossus_on_push | 0 | inherited from the handover, not reviewed |
| `00143F70` | colossus_on_wake | 0 | inherited from the handover, not reviewed |
| `00143FC8` | colossus_on_death | 0 | inherited from the handover, not reviewed |
| `00144010` | colossus_set_core_visible | 0 | inherited from the handover, not reviewed |
| `00144020` | colossus_aim_core_bone | 0 | inherited from the handover, not reviewed |
| `001440A0` | colossus_update_bone_fx | 0 | inherited from the handover, not reviewed |
| `00144100` | map_w47_j_colossus_update_bone_fx | 0 | inherited from the handover, not reviewed |
| `001441B0` | bone_fx_release_all | 0 | inherited from the handover, not reviewed |
| `001441F8` | bone_fx_release | 0 | inherited from the handover, not reviewed |
| `00144218` | HoverGuard_Init | 2 | When its parent is entity 0x1A: clears its goal, places it at the parent anchor, installs the hover_entity_* handlers and queues map_w38_g_hover_guard_drop_step. |
| `00144308` | map_w38_g_hover_guard_drop_step | 0 | inherited from the handover, not reviewed |
| `00144488` | map_w38_g_hover_guard_idle_step | 0 | inherited from the handover, not reviewed |
| `00144930` | hover_entity_update | 0 | inherited from the handover, not reviewed |
| `001449D0` | hover_entity_free_voice | 0 | inherited from the handover, not reviewed |
| `001449D8` | hover_entity_on_hit | 0 | inherited from the handover, not reviewed |
| `00144A48` | hover_entity_on_alert_rise | 0 | inherited from the handover, not reviewed |
| `00144AE0` | hover_entity_on_death | 0 | inherited from the handover, not reviewed |
| `00144B28` | map_w47_j_hover_knockback_step | 0 | inherited from the handover, not reviewed |
| `00144BB8` | hover_entity_beacon_alerted | 0 | inherited from the handover, not reviewed |
| `00144BF0` | HoverEntity_TurnToward | 2 | sits among the hover_entity_* functions; adds entity_actor_yaw_turn_step toward target_pos to the work turn_rate, clamps it to +-max_rate and damps it by 0.9 on overshoot or once the facing is within max_rate of the target yaw |
| `00144D18` | hover_entity_apply_velocity | 0 | inherited from the handover, not reviewed |
| `00144D78` | map_w47_j_hover_ease_pitch | 0 | inherited from the handover, not reviewed |
| `00144DE0` | HoverEntity_UpdateTrailFx | 2 | hover_entity_update calls it every frame while active; spawns effect 0x70 at the actor once, keeps the handle that hover_entity_release_trail_fx releases, and moves the effect to the actor |
| `00144E48` | hover_entity_release_trail_fx | 0 | inherited from the handover, not reviewed |
| `00144E68` | SentinelBeacon_Init | 2 | Arms a sentinel beacon whose child is entity 0x19: installs the beacon update, alert and shrink handlers, defaults and shares its engage range with the child, queues sentinel_beacon_idle. |
| `00144F10` | sentinel_beacon_idle | 0 | inherited from the handover, not reviewed |
| `00144F18` | sentinel_beacon_update | 0 | inherited from the handover, not reviewed |
| `00144F90` | map_w46_g_beacon_alert_step | 0 | inherited from the handover, not reviewed |
| `00145038` | map_w46_g_beacon_shrink_step | 0 | inherited from the handover, not reviewed |
| `001450F8` | sentinel_beacon_linked_active | 0 | inherited from the handover, not reviewed |
| `00145120` | map_w46_g_guardian_init | 0 | inherited from the handover, not reviewed |
| `00145208` | guardian_entity_step | 0 | inherited from the handover, not reviewed |
| `00145238` | guardian_entity_enter_a | 0 | inherited from the handover, not reviewed |
| `00145248` | guardian_entity_enter_b | 0 | inherited from the handover, not reviewed |
| `00145258` | map_w30_f_idle_nop | 0 | inherited from the handover, not reviewed |
| `00145260` | map_w30_f_patrol_step | 0 | inherited from the handover, not reviewed |
| `00145428` | map_w30_f_choose_turn_dir | 0 | inherited from the handover, not reviewed |
| `00145528` | map_w30_f_alert_dispatch | 0 | inherited from the handover, not reviewed |
| `00145578` | map_w30_f_attack_step | 0 | inherited from the handover, not reviewed |
| `00145760` | map_w35_j_leap_attack | 0 | inherited from the handover, not reviewed |
| `00145918` | map_w35_j_calc_leap_vel | 0 | inherited from the handover, not reviewed |
| `001459A8` | GuardianLeaper_SpinJump | 2 | entered from guardian_entity_enter_a; turns 27 degrees off the target, plays animation 9 and jumps, spins with accelerating yaw while entity_try_apply hits, lands, decays the spin, plays animation 14 and returns to map_w30_f_attack_step |
| `00145D08` | GuardianLeaper_Update | 2 | on_update installed by map_w46_g_guardian_init; aims the head bones while active, steps anim channels 2 and 1, wraps bone 2 pitch to -PI..PI while map_w30_f_attack_step runs and clears track_target each frame |
| `00145E08` | map_w35_j_check_target_in_sight | 0 | inherited from the handover, not reviewed |
| `00145EA8` | Guardian_CheckWeaponHit | 3 | The guardian weapon callback accepts a hit according to its idle animation test. |
| `00145EC8` | map_w35_j_can_react_b | 0 | inherited from the handover, not reviewed |
| `00145EE8` | map_w35_j_is_idle_anim | 0 | inherited from the handover, not reviewed |
| `00145EF8` | map_zone_b_on_hit | 0 | inherited from the handover, not reviewed |
| `00145F58` | map_zone_b_on_die | 0 | inherited from the handover, not reviewed |
| `00145F70` | map_zone_b_play_idle_motion | 0 | inherited from the handover, not reviewed |
| `00145FA8` | map_zone_b_set_jump_params | 0 | inherited from the handover, not reviewed |
| `00145FE8` | Leaper_HopAside | 2 | called by the map_w30_f patrol step after map_zone_b_set_jump_params; strafes, launches sideways with upward velocity after the take-off animation, spawns jump effects, returns 1 when the landing animation ends |
| `001462D8` | map_zone_b_spawn_jump_fx_a | 0 | inherited from the handover, not reviewed |
| `001463F0` | map_zone_b_aim_head_bones | 0 | inherited from the handover, not reviewed |
| `00146470` | map_zone_b_dispatch_enter_a | 0 | inherited from the handover, not reviewed |
| `001464A8` | map_zone_b_init_b | 0 | inherited from the handover, not reviewed |
| `001464E0` | map_zone_b_action_idle_b | 0 | inherited from the handover, not reviewed |
| `00146598` | map_w46_f_patrol_swoop | 0 | inherited from the handover, not reviewed |
| `00146888` | map_zone_b_action_attack_b | 0 | inherited from the handover, not reviewed |
| `001469B8` | Swooper_Lunge | 2 | queued by map_zone_b_action_swoop_b and map_w31_c_recover_push and a band handler of map_zone_b_action_idle_b; adds forward xz velocity bursts on animation 8 and hands over to map_zone_b_action_attack_b once in place |
| `00146C20` | map_zone_b_action_swoop_b | 0 | inherited from the handover, not reviewed |
| `00146DF8` | map_w46_f_calc_swoop_arc | 0 | inherited from the handover, not reviewed |
| `00146EF0` | Swooper_Update | 2 | Installed as on_update by map_zone_b_init_b; keeps the actor at or above ground height, clears the swoop height and steps its animation. |
| `00146F10` | map_w31_c_recover_push | 0 | inherited from the handover, not reviewed |
| `00146F60` | map_w31_c_on_wake | 0 | inherited from the handover, not reviewed |
| `00146FC0` | map_w31_c_init_hit_react | 0 | inherited from the handover, not reviewed |
| `00146FD0` | map_w31_c_init_burst_die | 0 | inherited from the handover, not reviewed |
| `00146FE0` | map_w39_g_init_behav | 0 | inherited from the handover, not reviewed |
| `00147018` | map_w39_g_idle_step | 0 | inherited from the handover, not reviewed |
| `00147100` | Ambusher_OrbitTarget | 2 | band step of map_w39_g_idle_step for entity 0x1F (others go to map_w31_c_state_ambush); orbits the target with enemy_set_orbit_dir and map_w46_a_strafe_orbit_step, reacts to the player strafe buttons, then flips orbit or hands over to enemy_leap_pursue / map_w46_f_leap_approach |
| `001474C8` | map_w31_c_state_ambush | 0 | inherited from the handover, not reviewed |
| `001475E0` | map_w43_f_ambush_wait | 0 | inherited from the handover, not reviewed |
| `00147700` | map_w31_c_noop | 0 | inherited from the handover, not reviewed |
| `00147708` | enemy_leap_slam | 0 | inherited from the handover, not reviewed |
| `00147850` | enemy_leap_pursue | 0 | inherited from the handover, not reviewed |
| `00147A28` | map_w46_f_leap_approach | 0 | inherited from the handover, not reviewed |
| `00147CF8` | map_w46_f_calc_leap_vel | 0 | inherited from the handover, not reviewed |
| `00147D88` | enemy_behav_step_sub | 0 | inherited from the handover, not reviewed |
| `00147D90` | enemy_behav_recover_push | 0 | inherited from the handover, not reviewed |
| `00147DE0` | enemy_behav_hit_react | 0 | inherited from the handover, not reviewed |
| `00147EB8` | enemy_behav_burst_die | 0 | inherited from the handover, not reviewed |
| `00147EC0` | enemy_check_strafe_input | 0 | inherited from the handover, not reviewed |
| `00147F20` | enemy_set_orbit_dir | 0 | inherited from the handover, not reviewed |
| `00147F78` | map_w46_a_strafe_orbit_step | 0 | inherited from the handover, not reviewed |
| `00148210` | enemy_update_strafe_approach | 0 | inherited from the handover, not reviewed |
| `00148330` | enemy_flip_orbit_dir | 0 | inherited from the handover, not reviewed |
| `00148360` | map_w46_a_flyer_init | 0 | inherited from the handover, not reviewed |
| `001483E8` | enemy_flyer_idle | 0 | inherited from the handover, not reviewed |
| `00148470` | map_w38_h_flyer_takeoff | 0 | inherited from the handover, not reviewed |
| `001485A8` | map_w43_a_flyer_hover | 0 | inherited from the handover, not reviewed |
| `001486F0` | map_w38_h_flyer_spit_attack | 0 | inherited from the handover, not reviewed |
| `001488A0` | enemy_flyer_swoop | 0 | inherited from the handover, not reviewed |
| `00148AB8` | enemy_flyer_pause | 0 | inherited from the handover, not reviewed |
| `00148B00` | enemy_flyer_on_hit | 0 | inherited from the handover, not reviewed |
| `00148B60` | enemy_flyer_on_wake | 0 | inherited from the handover, not reviewed |
| `00148BB0` | enemy_stalker_init | 0 | inherited from the handover, not reviewed |
| `00148BE0` | enemy_stalker_patrol | 0 | inherited from the handover, not reviewed |
| `00148D28` | enemy_stalker_wait | 0 | inherited from the handover, not reviewed |
| `00148DB8` | map_w46_a_stalker_die_step | 0 | inherited from the handover, not reviewed |
| `00148EE8` | enemy_stalker_die_fade | 0 | inherited from the handover, not reviewed |
| `00148F40` | map_w46_a_beholder_init | 0 | inherited from the handover, not reviewed |
| `00148FF8` | enemy_hover_orbit | 0 | inherited from the handover, not reviewed |
| `001490B0` | map_w46_a_beholder_hover_step | 0 | inherited from the handover, not reviewed |
| `00149170` | map_w46_a_beholder_beam_step | 0 | inherited from the handover, not reviewed |
| `001492D0` | map_beholder_update_eye | 0 | inherited from the handover, not reviewed |
| `00149330` | Beholder_StepWrappedAngle | 2 | Clamps *rate to +-limit degrees, adds it to *angle in radians and wraps the angle to -PI..PI; map_beholder_update_eye turns two eye bones with it. |
| `001493F8` | map_beholder_on_hit | 0 | inherited from the handover, not reviewed |
| `00149498` | map_beholder_on_extra | 0 | inherited from the handover, not reviewed |
| `001494A0` | map_w46_a_beholder_die_step | 0 | inherited from the handover, not reviewed |
| `001496E8` | map_beholder_set_hover_params | 0 | inherited from the handover, not reviewed |
| `00149700` | Beholder_DriftTowardTarget | 2 | Moves the controller by a local velocity of +-aim_pos[2] per axis, signed by where its target lies in the actor frame, and steps the two eye turn rates the same way. |
| `001497D0` | map_beholder_spawn_beam | 0 | inherited from the handover, not reviewed |
| `00149880` | map_beholder_set_voice | 0 | inherited from the handover, not reviewed |
| `001498D8` | map_w46_a_sentry_init | 0 | inherited from the handover, not reviewed |
| `00149920` | map_sentry_action_idle | 0 | inherited from the handover, not reviewed |
| `00149978` | map_sentry_action_turn | 0 | inherited from the handover, not reviewed |
| `00149AB8` | map_w47_j_sentry_action_attack | 0 | inherited from the handover, not reviewed |
| `00149C10` | map_sentry_cleanup | 0 | inherited from the handover, not reviewed |
| `00149C18` | map_sentry_on_hit | 0 | inherited from the handover, not reviewed |
| `00149C60` | map_sentry_on_die | 0 | inherited from the handover, not reviewed |
| `00149C80` | map_lurker_init | 0 | inherited from the handover, not reviewed |
| `00149D50` | map_lurker_action_idle | 0 | inherited from the handover, not reviewed |
| `00149DD8` | map_lurker_action_alert | 0 | inherited from the handover, not reviewed |
| `00149EE8` | Lurker_TurnToTarget | 2 | fourth band handler of map_lurker_action_step; keeps turning toward the target at 10 degrees a frame while it is within 10 degrees, else plays turn anim 0xE and lerps the yaw toward the target over 20 frames; leaves for map_lurker_action_attack / Lurker_AimSpit when the band changes |
| `0014A0B8` | map_lurker_action_step | 0 | inherited from the handover, not reviewed |
| `0014A238` | Lurker_Strafe | 2 | second band handler of map_lurker_action_step; turns toward the target and moves the lurker sideways (side from entity_w36_h_anchor_side_sign inside its area, else func_0012CE88) while anim 0xB plays, then re-picks the band handler |
| `0014A3B0` | map_lurker_action_attack | 0 | inherited from the handover, not reviewed |
| `0014A500` | Lurker_AimSpit | 2 | third band handler of map_lurker_action_step (also the strafe band of Lurker_TurnToTarget); faces the target (50 degrees a frame within 5 degrees, else turn anim 0xE and a 20-frame yaw lerp) and queues map_w49_d_lurker_spit after 120 frames |
| `0014A708` | map_w49_d_lurker_spit | 0 | inherited from the handover, not reviewed |
| `0014A880` | map_lurker_cleanup | 0 | inherited from the handover, not reviewed |
| `0014A8B0` | map_lurker_on_hit | 0 | inherited from the handover, not reviewed |
| `0014A8F8` | map_lurker_on_extra | 0 | inherited from the handover, not reviewed |
| `0014A940` | map_lurker_on_die | 0 | inherited from the handover, not reviewed |
| `0014A948` | map_stalker_alloc_voice | 0 | inherited from the handover, not reviewed |
| `0014A968` | map_w49_d_stalker_init | 0 | inherited from the handover, not reviewed |
| `0014AA18` | map_stalker_action_init | 0 | inherited from the handover, not reviewed |
| `0014AAA8` | map_stalker_action_emerge | 0 | inherited from the handover, not reviewed |
| `0014ABE8` | map_stalker_action_chase | 0 | inherited from the handover, not reviewed |
| `0014AD58` | map_stalker_action_wait | 0 | inherited from the handover, not reviewed |
| `0014AE48` | map_stalker_cleanup | 0 | inherited from the handover, not reviewed |
| `0014AE78` | map_stalker_on_hit | 0 | inherited from the handover, not reviewed |
| `0014AF58` | map_stalker_on_die | 0 | inherited from the handover, not reviewed |
| `0014AFA8` | map_stalker_action_submerge | 0 | inherited from the handover, not reviewed |
| `0014B0D8` | map_stalker_set_phase | 0 | inherited from the handover, not reviewed |
| `0014B0E0` | map_stalker_get_phase | 0 | inherited from the handover, not reviewed |
| `0014B0E8` | map_stalker_reset_swim | 0 | inherited from the handover, not reviewed |
| `0014B0F8` | map_w49_d_stalker_swim_step | 0 | inherited from the handover, not reviewed |
| `0014B2C0` | map_w49_d_guardian_init | 0 | inherited from the handover, not reviewed |
| `0014B338` | map_guardian_action_idle | 0 | inherited from the handover, not reviewed |
| `0014B3A0` | map_guardian_branch_lunge | 0 | inherited from the handover, not reviewed |
| `0014B3E0` | map_guardian_branch_approach | 0 | inherited from the handover, not reviewed |
| `0014B420` | map_guardian_branch_patrol | 0 | inherited from the handover, not reviewed |
| `0014B4C8` | map_guardian_branch_guard | 0 | inherited from the handover, not reviewed |
| `0014B528` | Guardian_TurnToTarget | 3 | fifth band handler of the guardian (map_ops5.c table); turns at once when the target is within 10 degrees, else plays turn anim 0xF and lerps the yaw toward the target over 30 frames, then map_guardian_check_transitions or back to map_guardian_action_idle |
| `0014B688` | map_w49_e_guardian_cast | 0 | inherited from the handover, not reviewed |
| `0014B7C0` | map_guardian_action_approach | 0 | inherited from the handover, not reviewed |
| `0014B898` | map_w49_e_guardian_combo | 0 | inherited from the handover, not reviewed |
| `0014BA78` | map_guardian_action_lunge | 0 | inherited from the handover, not reviewed |
| `0014BC00` | map_guardian_cleanup | 0 | inherited from the handover, not reviewed |
| `0014BC40` | map_guardian_on_hit | 0 | inherited from the handover, not reviewed |
| `0014BC88` | map_guardian_check_transitions | 0 | inherited from the handover, not reviewed |
| `0014BCC8` | map_guardian_play_idle | 0 | inherited from the handover, not reviewed |
| `0014BD10` | map_guardian_check_wait | 0 | inherited from the handover, not reviewed |
| `0014BD50` | map_w44_a_reset_action | 0 | inherited from the handover, not reviewed |
| `0014BD60` | map_w44_a_reset_timers | 0 | inherited from the handover, not reviewed |
| `0014BD70` | map_w44_a_guardian_chase_step | 0 | inherited from the handover, not reviewed |
| `0014BF40` | map_w30_b_nop | 0 | inherited from the handover, not reviewed |
| `0014BF48` | map_w30_b_init | 0 | inherited from the handover, not reviewed |
| `0014BFE0` | map_w30_b_special_action | 0 | inherited from the handover, not reviewed |
| `0014C220` | map_w30_b_attack_action | 0 | inherited from the handover, not reviewed |
| `0014C380` | map_w30_b_on_hit | 0 | inherited from the handover, not reviewed |
| `0014C3F8` | map_w30_b_on_die | 0 | inherited from the handover, not reviewed |
| `0014C4D8` | mapobj_step_idle_motion | 0 | inherited from the handover, not reviewed |
| `0014C4F8` | mapobj_nop_action | 0 | inherited from the handover, not reviewed |
| `0014C500` | mapobj_step_chase_motion | 0 | inherited from the handover, not reviewed |
| `0014C560` | mapobj_update_primary | 0 | inherited from the handover, not reviewed |
| `0014C5E8` | mapobj_register_callbacks | 0 | inherited from the handover, not reviewed |
| `0014C620` | mapobj_trigger_death_fx | 0 | inherited from the handover, not reviewed |
| `0014C630` | mapobj_spawn_bone17_fx | 0 | inherited from the handover, not reviewed |
| `0014C658` | map_w49_e_mapobj_attack_step | 0 | inherited from the handover, not reviewed |
| `0014C748` | mapobj_toggle_attack_anim | 0 | inherited from the handover, not reviewed |
| `0014C760` | mapobj_blend_idle_anim | 0 | inherited from the handover, not reviewed |
| `0014C790` | mapobj_aim_upper_bones | 0 | inherited from the handover, not reviewed |
| `0014C810` | mapobj_set_action | 0 | inherited from the handover, not reviewed |
| `0014C820` | mapobj_set_action_if_changed | 0 | inherited from the handover, not reviewed |
| `0014C840` | map_w49_e_winged_init | 0 | inherited from the handover, not reviewed |
| `0014C968` | mapobj_winged_hover_rise | 0 | inherited from the handover, not reviewed |
| `0014CA60` | map_w49_e_winged_hover | 0 | inherited from the handover, not reviewed |
| `0014CC10` | mapobj_winged_retreat | 0 | inherited from the handover, not reviewed |
| `0014CC68` | mapobj_winged_finish_step | 0 | inherited from the handover, not reviewed |
| `0014CCD0` | mapobj_winged_turn_and_fly | 0 | inherited from the handover, not reviewed |
| `0014CD88` | map_w48_e_wing_strafe_shoot | 0 | inherited from the handover, not reviewed |
| `0014CF60` | map_w48_e_winged_fire_spell | 0 | inherited from the handover, not reviewed |
| `0014D028` | mapobj_winged_spawn_bone14_fx | 0 | inherited from the handover, not reviewed |
| `0014D050` | mapobj_winged_toggle_shot_anim | 0 | inherited from the handover, not reviewed |
| `0014D068` | mapobj_winged_blend_idle | 0 | inherited from the handover, not reviewed |
| `0014D098` | mapobj_winged_update | 0 | inherited from the handover, not reviewed |
| `0014D138` | mapobj_winged_aim_bones | 0 | inherited from the handover, not reviewed |
| `0014D1E0` | mapobj_winged_update_wings | 0 | inherited from the handover, not reviewed |
| `0014D338` | mapobj_winged_on_hit | 0 | inherited from the handover, not reviewed |
| `0014D378` | mapobj_winged_nop | 0 | inherited from the handover, not reviewed |
| `0014D380` | mapobj_winged_on_damage | 0 | inherited from the handover, not reviewed |
| `0014D3D0` | map_w44_a_wing_play_idle | 0 | inherited from the handover, not reviewed |
| `0014D3F0` | map_w44_a_wing_nop | 0 | inherited from the handover, not reviewed |
| `0014D3F8` | map_w44_a_wing_strafe_step | 0 | inherited from the handover, not reviewed |
| `0014D510` | map_w44_a_wing_calc_strafe_sign | 0 | inherited from the handover, not reviewed |
| `0014D5F0` | map_w31_b_idle_step | 0 | inherited from the handover, not reviewed |
| `0014D650` | map_w31_b_move_forward_step | 0 | inherited from the handover, not reviewed |
| `0014D6B0` | map_w31_b_rise_step | 0 | inherited from the handover, not reviewed |
| `0014D7A0` | map_w31_b_descend_step | 0 | inherited from the handover, not reviewed |
| `0014D890` | map_w31_b_select_action | 0 | inherited from the handover, not reviewed |
| `0014D8D0` | map_w31_b_set_wing_bones_visible | 0 | inherited from the handover, not reviewed |
| `0014D8E8` | map_w31_b_set_action | 0 | inherited from the handover, not reviewed |
| `0014D8F8` | map_w31_b_set_action_if_changed | 0 | inherited from the handover, not reviewed |
| `0014D918` | map_w31_b_get_target_height_diff | 0 | inherited from the handover, not reviewed |
| `0014D930` | WingedFlyer_Init | 2 | clears the map_w31_i pitch/yaw/move speeds, hides the wing bones 2-5 from animation, installs map_w31_i_update_flyer and the map_w30_c flyer hit/death handlers, defaults height_limit/clip_dist, queues map_w31_b_nop_init and sets the map_w31_i pitch/yaw/move callbacks |
| `0014DA78` | map_w31_b_nop_init | 0 | inherited from the handover, not reviewed |
| `0014DA80` | map_w31_b_approach_step | 0 | inherited from the handover, not reviewed |
| `0014DAB8` | map_w31_b_nop_a | 0 | inherited from the handover, not reviewed |
| `0014DAC0` | map_w31_b_nop_b | 0 | inherited from the handover, not reviewed |
| `0014DAC8` | map_w44_a_flyer_pitch_step | 0 | inherited from the handover, not reviewed |
| `0014DC98` | map_w45_c_flyer_yaw_step | 0 | inherited from the handover, not reviewed |
| `0014DDD8` | map_w31_i_step_move_speed | 0 | inherited from the handover, not reviewed |
| `0014DEA0` | map_w31_i_ease_move_speed | 0 | inherited from the handover, not reviewed |
| `0014DEB8` | map_w31_i_set_cb_b | 0 | inherited from the handover, not reviewed |
| `0014DEC8` | map_w31_i_set_cb_a | 0 | inherited from the handover, not reviewed |
| `0014DED8` | map_w31_i_set_cb_c | 0 | inherited from the handover, not reviewed |
| `0014DEE8` | map_w31_i_set_cb_c_if_changed | 0 | inherited from the handover, not reviewed |
| `0014DF08` | map_w31_i_update_flyer | 0 | inherited from the handover, not reviewed |
| `0014E0A8` | map_w31_i_update_wings | 0 | inherited from the handover, not reviewed |
| `0014E118` | map_w30_c_nop_init | 0 | inherited from the handover, not reviewed |
| `0014E120` | map_w30_c_cleanup_voice | 0 | inherited from the handover, not reviewed |
| `0014E150` | map_w30_c_enter_state_a | 0 | inherited from the handover, not reviewed |
| `0014E160` | map_w30_c_fall_and_deactivate | 0 | inherited from the handover, not reviewed |
| `0014E248` | map_w30_c_nop_hit | 0 | inherited from the handover, not reviewed |
| `0014E250` | map_w30_c_nop_die | 0 | inherited from the handover, not reviewed |
| `0014E258` | WingedFlyer_UpdateFx | 2 | map_w31_i_update_flyer (the on_update WingedFlyer_Init installs) calls it every frame; spawns effect 0x6C at the actor once, keeps the handle that map_w30_c_clear_effect releases, and moves the effect's particle to the actor |
| `0014E2C8` | map_w30_c_clear_effect | 0 | inherited from the handover, not reviewed |
| `0014E2E8` | Flyer_Init | 3 | installs the flyer callbacks (mapobj_flyer_on_hit, mapobj_flyer_check_aggro, flyer on_update), sets the flyer goal to the anchor and queues map_w41_h_flyer_hover for entity 0x26, else map_w30_c_flyer_idle_setup |
| `0014E3E8` | map_w30_c_flyer_idle_setup | 0 | inherited from the handover, not reviewed |
| `0014E450` | map_w41_h_flyer_takeoff | 0 | inherited from the handover, not reviewed |
| `0014E608` | map_w41_h_flyer_hover | 0 | inherited from the handover, not reviewed |
| `0014E740` | mapobj_flyer_land_or_recover | 0 | inherited from the handover, not reviewed |
| `0014E7A8` | mapobj_flyer_swoop_attack | 0 | inherited from the handover, not reviewed |
| `0014E960` | mapobj_flyer_roost_attack | 0 | inherited from the handover, not reviewed |
| `0014EA70` | mapobj_flyer_spawn_proj | 0 | inherited from the handover, not reviewed |
| `0014EAD0` | mapobj_flyer_steer_to_goal | 0 | inherited from the handover, not reviewed |
| `0014EC58` | Flyer_Update | 3 | installed as on_update by Flyer_Init; per frame clamps the vertical velocity, eases the body to the flyer goal_pos, steps the anim channels and tilts the wings |
| `0014EDF8` | Flyer_ReactToWeaponHit | 3 | An idle flyer hit by the weapon begins death for variant six or queues takeoff for the others. |
| `0014EE68` | mapobj_flyer_check_slot_aggro | 0 | inherited from the handover, not reviewed |
| `0014EEF0` | map_w48_e_flyer_evade_check | 0 | inherited from the handover, not reviewed |
| `0014F160` | mapobj_flyer_on_hit | 0 | inherited from the handover, not reviewed |
| `0014F1D8` | mapobj_flyer_on_die | 0 | inherited from the handover, not reviewed |
| `0014F210` | mapobj_flyer_is_idle_state | 0 | inherited from the handover, not reviewed |
| `0014F240` | mapobj_flyer_get_alert_level | 0 | inherited from the handover, not reviewed |
| `0014F298` | mapobj_flyer_play_anim_a | 0 | inherited from the handover, not reviewed |
| `0014F2E0` | mapobj_flyer_play_anim_b | 0 | inherited from the handover, not reviewed |
| `0014F328` | mapobj_flyer_tilt_wings | 0 | inherited from the handover, not reviewed |
| `0014F480` | mapobj_flyer_set_goal_pos | 0 | inherited from the handover, not reviewed |
| `0014F490` | mapobj_flyer_set_orbit_goal | 0 | inherited from the handover, not reviewed |
| `0014F550` | Flyer_GetAnimPhase | 2 | While the flyer channel-1 animation is its current one, maps bone 10 frame over the clip duration to -1..1 (mapobj_flyer_steer_to_goal steers with it); frame 20 triggers func_0012F9C0. |
| `0014F5F8` | mapobj_flyer_start_death | 0 | inherited from the handover, not reviewed |
| `0014F618` | mapobj_flyer_get_variant_idx | 0 | inherited from the handover, not reviewed |
| `0014F680` | mapobj_drake_enter_init | 0 | inherited from the handover, not reviewed |
| `0014F690` | mapobj_drake_init | 0 | inherited from the handover, not reviewed |
| `0014F728` | mapobj_drake_idle | 0 | inherited from the handover, not reviewed |
| `0014F7F8` | Drake_BreathAttack | 2 | queued by mapobj_drake_idle; plays anim 2, raises the aim, allocates voice 4 at bone 8, emits breath through mapobj_drake_emit_breath until step_timer reaches 128, then returns to mapobj_drake_idle |
| `0014FA18` | map_w38_j_drake_update | 0 | inherited from the handover, not reviewed |
| `0014FBA0` | mapobj_drake_set_aim_target | 0 | inherited from the handover, not reviewed |
| `0014FBD0` | mapobj_drake_emit_breath | 0 | inherited from the handover, not reviewed |
| `0014FC68` | mapobj_leap_move_step | 0 | inherited from the handover, not reviewed |
| `0014FDF8` | MapObject_BlockWeaponDamage | 3 | The weapon callback returns two so Collision_CheckWeaponHits skips damage and still checks the hit effect. |
| `0014FE00` | effect_get_burst_count | 0 | inherited from the handover, not reviewed |
| `0014FE08` | effect_burst_trigger | 0 | inherited from the handover, not reviewed |
| `0014FE10` | effect_burst_run | 0 | inherited from the handover, not reviewed |
| `0014FE30` | effect_burst_step | 0 | inherited from the handover, not reviewed |
| `0014FF38` | effect_push_step_primary | 0 | inherited from the handover, not reviewed |
| `0014FF58` | effect_sfx_motion_primary | 0 | inherited from the handover, not reviewed |
| `0014FF78` | effect_motion_mask_primary | 0 | inherited from the handover, not reviewed |
| `0014FF98` | effect_push_and_step_motion | 0 | inherited from the handover, not reviewed |
| `00150070` | effect_sfx_and_step_motion | 0 | inherited from the handover, not reviewed |
| `001500C8` | Actor_PlayHitReaction | 2 | step 0 picks variant (action_param + 1 if the previous step was the on_hit_a/on_hit_b handler, else rand) mod 3 and frees the voice; later steps play anim_base + variant on every channel in part_mask, returning 1 once all finished; called by effect_sfx_and_step_motion |
| `001501D8` | effect_free_voice_cb | 0 | inherited from the handover, not reviewed |
| `001501E0` | effect_is_within_arena | 0 | inherited from the handover, not reviewed |
| `00150220` | effect_set_origin | 0 | inherited from the handover, not reviewed |
| `00150240` | map_zone_c_get_parent_track_target | 0 | inherited from the handover, not reviewed |
| `00150280` | map_zone_c_is_parent_dead | 0 | inherited from the handover, not reviewed |
| `001502C0` | map_zone_c_beam_init | 0 | inherited from the handover, not reviewed |
| `001503C0` | Beam_StartAttackOnWeaponHit | 3 | The weapon hit callback starts a beam attack and allows the damage calculation. |
| `001503E0` | effect_beam_on_trigger_b | 0 | inherited from the handover, not reviewed |
| `00150400` | map_zone_c_beam_attack | 0 | inherited from the handover, not reviewed |
| `001505F8` | effect_beam_recover | 0 | inherited from the handover, not reviewed |
| `00150658` | map_w47_a_guardian_aim_update | 0 | inherited from the handover, not reviewed |
| `001507B8` | effect_beam_start_attack | 0 | inherited from the handover, not reviewed |
| `00150810` | effect_beam_set_mode | 0 | inherited from the handover, not reviewed |
| `00150818` | effect_beam_play_voice | 0 | inherited from the handover, not reviewed |
| `00150878` | map_w47_a_guardian_init | 0 | inherited from the handover, not reviewed |
| `00150988` | effect_guardian_spawn | 0 | inherited from the handover, not reviewed |
| `00150A30` | map_zone_c_guardian_wake | 0 | inherited from the handover, not reviewed |
| `00150B08` | map_zone_c_guardian_idle | 0 | inherited from the handover, not reviewed |
| `00150C00` | map_w47_a_guardian_attack_a | 0 | inherited from the handover, not reviewed |
| `00150D40` | map_zone_c_guardian_attack_b | 0 | inherited from the handover, not reviewed |
| `00150EF8` | map_zone_c_guardian_update | 0 | inherited from the handover, not reviewed |
| `00151040` | map_zone_c_guardian_aim_head | 0 | inherited from the handover, not reviewed |
| `00151198` | map_zone_c_guardian_on_hit | 0 | inherited from the handover, not reviewed |
| `00151200` | map_w35_i_guardian_die | 0 | inherited from the handover, not reviewed |
| `001512A0` | map_w35_i_set_anim_mode | 0 | inherited from the handover, not reviewed |
| `001512E8` | map_w35_i_set_track_mode | 0 | inherited from the handover, not reviewed |
| `00151330` | Guardian_StepAndAimHead | 2 | turns to the target, side-steps and steps forward/back by target band (entity_actor_move_strafe), holds height over the anchor, eases body yaw, and when asked clamps the head pitch toward the target; called by the zone C guardian attack steps |
| `00151640` | map_w35_i_set_eye_visible | 0 | inherited from the handover, not reviewed |
| `00151658` | map_w35_i_is_eye_visible | 0 | inherited from the handover, not reviewed |
| `00151670` | map_w47_a_is_target_in_aim_cone | 0 | inherited from the handover, not reviewed |
| `001516E8` | map_w35_i_fire_beam | 0 | inherited from the handover, not reviewed |
| `00151800` | map_w30_d_enter | 0 | inherited from the handover, not reviewed |
| `00151810` | map_w30_d_init | 0 | inherited from the handover, not reviewed |
| `00151998` | map_w30_d_dive_reset | 0 | inherited from the handover, not reviewed |
| `00151AA8` | map_w30_d_idle_choose | 0 | inherited from the handover, not reviewed |
| `00151B60` | map_w30_d_swoop_step | 0 | inherited from the handover, not reviewed |
| `00151D00` | effect_behav_emerge_step | 0 | inherited from the handover, not reviewed |
| `00151E70` | effect_behav_raise_head | 0 | inherited from the handover, not reviewed |
| `00151F68` | effect_behav_hover_cycle | 0 | inherited from the handover, not reviewed |
| `001520F0` | effect_behav_dive_finish | 0 | inherited from the handover, not reviewed |
| `001522B8` | effect_behav_primary_update | 0 | inherited from the handover, not reviewed |
| `001523B0` | effect_behav_retract_step | 0 | inherited from the handover, not reviewed |
| `001524D8` | effect_behav_rand_slot | 0 | inherited from the handover, not reviewed |
| `001524F8` | effect_behav_init_slot | 0 | inherited from the handover, not reviewed |
| `00152548` | effect_behav_copy_spawn_pos | 0 | inherited from the handover, not reviewed |
| `00152560` | effect_behav_set_neck_visible | 0 | inherited from the handover, not reviewed |
| `00152580` | effect_behav_aim_neck_bones | 0 | inherited from the handover, not reviewed |
| `00152628` | effect_behav_aim_wing_bones | 0 | inherited from the handover, not reviewed |
| `00152778` | map_w47_a_spawn_splash_fx | 0 | inherited from the handover, not reviewed |
| `001528E0` | effect_behav_calc_flap_wave | 0 | inherited from the handover, not reviewed |
| `00152970` | effect_orb_enter | 0 | inherited from the handover, not reviewed |
| `00152980` | Orb_Init | 2 | effect_orb_enter queues it as the first step; it installs the orb update, hit, child-hit and damage handlers, clears the linked bone effect and picks the first mode with effect_orb_choose_mode. |
| `00152A10` | effect_orb_idle_wait | 0 | inherited from the handover, not reviewed |
| `00152AC8` | map_w39_e_orb_sweep_attack | 0 | inherited from the handover, not reviewed |
| `00152B88` | Orb_FireVolley | 2 | Orb step: after a random wait spawns spell 0xAA at a random distance around the orb, turning the aim each shot, for a random number of shots, then effect_orb_choose_mode. |
| `00152D58` | Orb_ChargeTarget | 2 | Orb step: after a random hover sets its velocity toward the target, steers at it and applies its hit (entity_try_apply mode 2) once while fast enough; heading away ends the charge. |
| `00152FB0` | effect_orb_update | 0 | inherited from the handover, not reviewed |
| `00153060` | effect_orb_check_child_hit | 0 | inherited from the handover, not reviewed |
| `001530C8` | effect_orb_on_hit | 0 | inherited from the handover, not reviewed |
| `00153128` | effect_orb_on_damage | 0 | inherited from the handover, not reviewed |
| `00153238` | effect_orb_steer_hover | 0 | inherited from the handover, not reviewed |
| `00153380` | effect_orb_choose_mode | 0 | inherited from the handover, not reviewed |
| `001533F0` | enemy_w48_f_set_linked_progress | 0 | inherited from the handover, not reviewed |
| `00153428` | effect_orb_set_linked_param | 0 | inherited from the handover, not reviewed |
| `00153440` | effect_orb_update_child_rings | 0 | inherited from the handover, not reviewed |
| `001534D8` | enemy_w44_i_count_active_spawns | 0 | inherited from the handover, not reviewed |
| `00153538` | enemy_w44_i_deactivate_spawns | 0 | inherited from the handover, not reviewed |
| `001535A8` | enemy_w44_i_hop_step | 0 | inherited from the handover, not reviewed |
| `001536A0` | entity_clamp_arena_pos | 0 | inherited from the handover, not reviewed |
| `00153798` | OrbChild_Init | 3 | The start table entry for actor 0x30 chooses a cyclic offset, optionally places the model relative to its parent and installs the orb child motion, hit, guard and death callbacks. |
| `00153910` | OrbChild_WaitForParent | 3 | Actor 0x30 checks for the orb parent 0x2E. Waits for the parent to become active before enabling the voice and entering the attack cycle. |
| `001539A8` | OrbChild_RunAttackCycle | 3 | Actor 0x30 checks for the orb parent 0x2E. Alternates a timed pursuit and braking phase before casting towards an offset from the target. |
| `00153B08` | OrbChild_PursueTarget | 3 | Actor 0x30 checks for the orb parent 0x2E. Steers in the target direction and cycles through the offset table while moving forward. |
| `00153CC0` | OrbChild_Brake | 3 | Actor 0x30 checks for the orb parent 0x2E. Scales the velocity by the braking factor and applies it to the model. |
| `00153CC8` | OrbChild_Idle | 3 | Actor 0x30 checks for the orb parent 0x2E. The empty motion callback is installed at initialisation before the pursuit starts. |
| `00153CD0` | OrbChild_Update | 3 | Actor 0x30 checks for the orb parent 0x2E. Increments the action timer, runs the active motion callback and clamps the model to the arena. |
| `00153D10` | OrbChild_CheckSpellOwner | 3 | Actor 0x30 checks for the orb parent 0x2E. Tests the spell owner against the parent and the matching controllers in its child list. |
| `00153DA0` | OrbChild_RecoverFromHit | 3 | Actor 0x30 checks for the orb parent 0x2E. Adds vertical velocity while waiting to restart the attack cycle after a hit. |
| `00153DF8` | OrbChild_ShrinkOnDeath | 3 | Actor 0x30 checks for the orb parent 0x2E. Frees the voice and shrinks all three model axes until deactivation. |
| `00153E88` | OrbChild_SetMotion | 3 | Actor 0x30 checks for the orb parent 0x2E. Sets the motion callback and resets its state and timer. |
| `00153E98` | OrbChild_AdvanceOffset | 3 | Actor 0x30 checks for the orb parent 0x2E. Wraps the index modulo four and copies both coordinates of the next offset to the controller. |
| `00153ED0` | entity_ai_aim_at_target | 0 | inherited from the handover, not reviewed |
| `00153FD0` | entity_caster_init | 0 | inherited from the handover, not reviewed |
| `00154050` | entity_caster_idle | 0 | inherited from the handover, not reviewed |
| `001540C0` | enemy_w48_f_caster_decide | 0 | inherited from the handover, not reviewed |
| `001541C0` | entity_caster_attack_a | 0 | inherited from the handover, not reviewed |
| `001543B0` | enemy_w48_f_caster_attack_b | 0 | inherited from the handover, not reviewed |
| `00154598` | enemy_w48_f_caster_spell | 0 | inherited from the handover, not reviewed |
| `00154698` | entity_caster_on_hit | 0 | inherited from the handover, not reviewed |
| `001546F8` | entity_caster_on_die | 0 | inherited from the handover, not reviewed |
| `00154710` | entity_caster_update | 0 | inherited from the handover, not reviewed |
| `00154780` | entity_caster_aim_bones | 0 | inherited from the handover, not reviewed |
| `00154800` | Caster_IsSummonActive | 3 | The caster checks the active flag, owner and spell definition 0xAE before deciding whether to spawn a replacement. |
| `00154840` | Caster_EnsureSummon | 3 | Checks the linked spell and spawns a replacement from bone 11 if the active summon check fails. |
| `00154898` | Actor_ClearLinkedCounters | 3 | Clears the two counters at indices five and six in the linked actor work record. |
| `001548A8` | enemy_w48_f_caster_move | 0 | inherited from the handover, not reviewed |
| `00154A70` | entity_patrol_init | 0 | inherited from the handover, not reviewed |
| `00154B38` | enemy_act_c_init | 0 | inherited from the handover, not reviewed |
| `00154BD0` | enemy_act_c_wait_step | 0 | inherited from the handover, not reviewed |
| `00154CA8` | enemy_act_c_idle_turn | 0 | inherited from the handover, not reviewed |
| `00154DD8` | Strafe_HopAroundTarget | 2 | Step of an enemy that hops sideways around its target on animation frames 19/47, damps its velocity between hops and on frames 9/34 counts the hops down and picks lunge, watch or walk-home steps. |
| `001550C8` | enemy_act_c_hover_wait | 0 | inherited from the handover, not reviewed |
| `001551E8` | HomeReturn_WatchTarget | 2 | Step that turns to keep facing the target and after home_return_watch_time frames (or when the linked handler is the walk home) queues the walk back home. |
| `001554F8` | HomeReturn_WalkHome | 3 | Step that turns toward anchor_pos, walks there until within 300 units, turns half a circle and queues enemy_act_c_init. |
| `00155820` | enemy_act_c_lunge | 0 | inherited from the handover, not reviewed |
| `00155930` | enemy_act_c_on_hit | 0 | inherited from the handover, not reviewed |
| `00155978` | enemy_act_c_on_state_change | 0 | inherited from the handover, not reviewed |
| `001559F0` | enemy_act_c_update_linked | 0 | inherited from the handover, not reviewed |
| `00155A40` | enemy_act_c_aim_head | 0 | inherited from the handover, not reviewed |
| `00155A90` | enemy_act_c_check_linked_los | 0 | inherited from the handover, not reviewed |
| `00155B58` | enemy_act_c_has_linked_track | 0 | inherited from the handover, not reviewed |
| `00155B78` | enemy_act_c_get_linked_handler | 0 | inherited from the handover, not reviewed |
| `00155BA0` | enemy_w30_a_linked_dist_xz | 0 | inherited from the handover, not reviewed |
| `00155BE0` | enemy_w30_a_nop_a | 0 | inherited from the handover, not reviewed |
| `00155BE8` | enemy_w30_a_nop_b | 0 | inherited from the handover, not reviewed |
| `00155BF0` | enemy_w30_a_dispatch_by_band | 0 | inherited from the handover, not reviewed |
| `00155C98` | enemy_w30_a_enter_wyvern_init | 0 | inherited from the handover, not reviewed |
| `00155CA8` | Wyvern_Init | 2 | The wyvern entry handler queues this function to initialise the body chain, install callbacks and start the sweep step. |
| `00155ED8` | enemy_w30_a_wyvern_alert | 0 | inherited from the handover, not reviewed |
| `00155F50` | enemy_w30_a_wyvern_chase | 0 | inherited from the handover, not reviewed |
| `00156178` | Wyvern_FlyToGoalAndLand | 1 | step handler: turns toward the target or swims to the goal at 0x30/0x34/0x54, plays the land animation (anim 9) with a landing hit, folds the wings (anim 8), then queues enemy_w41_e_wyvern_combo_step |
| `00156420` | enemy_w41_e_wyvern_combo_step | 0 | inherited from the handover, not reviewed |
| `00156678` | enemy_w37_j_wyvern_sweep_step | 0 | inherited from the handover, not reviewed |
| `00156890` | Wyvern_Update | 2 | Wyvern_Init installs it as on_update to aim the body chain, run the current action and update the tail and timers. |
| `00156A10` | Wyvern_CheckWeaponRecoil | 3 | Queues recoil when the weapon hit point lies near bone 23 or 24. |
| `00156AA0` | enemy_wyvern_on_hit | 0 | inherited from the handover, not reviewed |
| `00156AF8` | enemy_wyvern_update_death | 0 | inherited from the handover, not reviewed |
| `00156B60` | enemy_w46_d_wyvern_takeoff_step | 0 | inherited from the handover, not reviewed |
| `00156C88` | enemy_wyvern_on_collide | 0 | inherited from the handover, not reviewed |
| `00156CA0` | enemy_wyvern_action_idle | 0 | inherited from the handover, not reviewed |
| `00156D18` | enemy_w46_d_wyvern_action_takeoff | 0 | inherited from the handover, not reviewed |
| `00156E08` | enemy_wyvern_action_hover | 0 | inherited from the handover, not reviewed |
| `00156F28` | enemy_wyvern_action_descend | 0 | inherited from the handover, not reviewed |
| `00156F80` | enemy_wyvern_action_recoil | 0 | inherited from the handover, not reviewed |
| `00157018` | enemy_w40_g_update_wing_aim | 0 | inherited from the handover, not reviewed |
| `001570F8` | Wyvern_AimBodyChain | 1 | the wyvern update (on_update set by Wyvern_Init) fills seven points from bones 13-18 at ground height and passes them here; it aims bones 12-18 one after another, each from its parent bone, at the point mirrored through the bone, with per-bone limits and rates, rebuilding each bone matrix |
| `00157258` | enemy_w40_g_update_tail_aim | 0 | inherited from the handover, not reviewed |
| `001573D0` | enemy_wyvern_aim_wing | 0 | inherited from the handover, not reviewed |
| `00157440` | enemy_wyvern_reset_swim | 0 | inherited from the handover, not reviewed |
| `00157458` | enemy_wyvern_step_swim | 0 | inherited from the handover, not reviewed |
| `001575D8` | enemy_w46_d_wyvern_spawn_breath | 0 | inherited from the handover, not reviewed |
| `001576C8` | enemy_wyvern_nop | 0 | inherited from the handover, not reviewed |
| `001576D8` | enemy_wyvern_check_dead | 0 | inherited from the handover, not reviewed |
| `00157708` | enemy_wyvern_set_action | 0 | inherited from the handover, not reviewed |
| `00157718` | WindZone_Init | 2 | Sets wind_zone_think as the update callback and queues wind_zone_setup as the first step of a wind zone controller. |
| `00157760` | wind_zone_setup | 0 | inherited from the handover, not reviewed |
| `001577C0` | WindZone_PushCamera | 2 | Step of a wind zone: adds the push from WindZone_CalcPush to game_camera.pos x/z, damps the drift; the debug button queues wind_zone_setup again. |
| `001578D8` | WindZone_CalcPush | 3 | Scales the zone facing by strength times the linear falloff over depth and half width of the camera position in the zone; 0 when the camera is outside. |
| `00157A50` | wind_zone_think | 0 | inherited from the handover, not reviewed |
| `00157AF0` | enemy_debug_menu_init | 0 | inherited from the handover, not reviewed |
| `00157B08` | enemy_w46_d_debug_menu_run | 0 | inherited from the handover, not reviewed |
| `00157B50` | enemy_debug_menu_set_state | 0 | inherited from the handover, not reviewed |
| `00157B60` | EnemyDebugMenu_RunMainPage | 2 | enemy_debug_menu_init opens it as the first page and the other pages return to it on button 0x4000; moves the cursor over the nine lines of enemy_debug_menu_pages and opens the selected page on button 0x2000 |
| `00157C58` | enemy_debug_menu_edit_flags | 0 | inherited from the handover, not reviewed |
| `00157CF0` | enemy_debug_menu_edit_params | 0 | inherited from the handover, not reviewed |
| `00157E40` | EnemyDebugMenu_EditBody | 3 | Edits HP, damage HP, radius and height through the debug menu and writes them back to the actor data and model. |
| `00157F38` | enemy_debug_menu_edit_scale | 0 | inherited from the handover, not reviewed |
| `00157FD8` | enemy_debug_menu_edit_transform | 0 | inherited from the handover, not reviewed |
| `00158130` | enemy_debug_menu_edit_hit_state | 0 | inherited from the handover, not reviewed |
| `00158200` | enemy_debug_menu_reset_pose | 0 | inherited from the handover, not reviewed |
| `00158280` | enemy_w47_c_debug_menu_edit_sfx | 0 | inherited from the handover, not reviewed |
| `001583F0` | enemy_debug_menu_noop | 0 | inherited from the handover, not reviewed |
| `001583F8` | shockwave_update_all | 0 | inherited from the handover, not reviewed |
| `00158480` | Shockwave_Spawn | 2 | takes the first free entry of the 32-entry shockwave pool (D_00205B70, run by shockwave_update_all), fills type, position, direction, strength, radius and duration, calls the type init from D_003306D8 and returns the entry (NULL when full) |
| `00158590` | shockwave_init_none | 0 | inherited from the handover, not reviewed |
| `00158598` | shockwave_init_expand_3d | 0 | inherited from the handover, not reviewed |
| `001585A8` | shockwave_init_ring_rise | 0 | inherited from the handover, not reviewed |
| `001585B8` | shockwave_init_ring_fade | 0 | inherited from the handover, not reviewed |
| `001585C8` | shockwave_update_push_3d | 0 | inherited from the handover, not reviewed |
| `00158680` | shockwave_update_expand_3d | 0 | inherited from the handover, not reviewed |
| `00158788` | shockwave_update_ring_rise | 0 | inherited from the handover, not reviewed |
| `00158890` | shockwave_update_ring_fade | 0 | inherited from the handover, not reviewed |
| `00158988` | shockwave_clear_all | 0 | inherited from the handover, not reviewed |
| `00158AD8` | Particle_Spawn | 3 | takes the first free slot of the 0x200-particle pool, zeroes it, sets kind/model/pos/rot/scale/colour, copies effect_particle_params and calls the kind init callback; returns the particle or NULL |
| `00158C38` | particle_dispatch_init | 0 | inherited from the handover, not reviewed |
| `00158C70` | particle_update_all | 0 | inherited from the handover, not reviewed |
| `00158CF0` | particle_init_flash | 0 | inherited from the handover, not reviewed |
| `00158D38` | particle_update_noop | 0 | inherited from the handover, not reviewed |
| `00158D40` | particle_init_orbit | 0 | inherited from the handover, not reviewed |
| `00158DC0` | particle_update_reset_color | 0 | inherited from the handover, not reviewed |
| `00158DF8` | enemy_w48_j_scatter_init | 0 | inherited from the handover, not reviewed |
| `00158F18` | Particle_StepTowardGoal | 3 | Moves pos a thirtieth of the way to the goal in its work area each call and spins rot[2] by 0.1, wrapped to -PI..PI. |
| `00158FC8` | Particle_InitMotion | 2 | Sets a 60-frame timer, resets the colour to 128 grey and fills the motion area (speed, accel and spin from scale/rot[2], cos/sin of rot[0] and rot[1]) that Particle_UpdateMotion reads. |
| `00159070` | Particle_UpdateMotion | 2 | Moves pos along the pitch/yaw direction by speed, adds accel to speed and spin to rot[2], grows scale with age and darkens the colour after frame 30 of 60. |
| `00159188` | enemy_w34_i_burst_init_b | 0 | inherited from the handover, not reviewed |
| `00159230` | enemy_w34_i_noop_a | 0 | inherited from the handover, not reviewed |
| `00159238` | enemy_w34_i_rise_init | 0 | inherited from the handover, not reviewed |
| `00159290` | enemy_w34_i_rise_update | 0 | inherited from the handover, not reviewed |
| `001592E0` | enemy_w34_i_orbit_init | 0 | inherited from the handover, not reviewed |
| `00159450` | enemy_w34_i_orbit_update | 0 | inherited from the handover, not reviewed |
| `00159578` | Particle_InitMotionKeepColor | 2 | Particle_InitMotion without the colour reset: 60-frame timer and the motion area (speed, accel, spin, cos/sin of pitch and yaw) from scale and rot. |
| `00159748` | enemy_w34_i_spray_init_b | 0 | inherited from the handover, not reviewed |
| `001597C8` | enemy_w34_i_noop_b | 0 | inherited from the handover, not reviewed |
| `00159800` | enemy_w34_i_noop_c | 0 | inherited from the handover, not reviewed |
| `00159808` | enemy_w34_i_neg_rot_init | 0 | inherited from the handover, not reviewed |
| `00159828` | enemy_w34_i_noop_d | 0 | inherited from the handover, not reviewed |
| `00159830` | Particle_InitColorFade | 2 | Sets the timer to duration and turns the target colour in the work area into a per-frame step over the frames from duration to fade_start. |
| `001598A8` | Particle_UpdateArch | 2 | Update callback of particle kind 11 (update table D_00330830; init Particle_InitColorFade): rolls rot[1] with the angle wrap, widens scale x/z from 0 to width over the duration unless keep_width, sets scale y to height * sinf(timer * PI / duration), fades the colour |
| `00159B20` | enemy_w34_i_matrix_fade_init | 0 | inherited from the handover, not reviewed |
| `00159C70` | Particle_UpdateFlyDir | 2 | Update callback of particle kind 12 (update table D_00330830): moves pos back along the direction its init (enemy_w34_i_matrix_fade_init) set, at a speed changed by accel each frame, or with flag 0x10 snaps behind the player and offsets by the distance flown; colour fade |
| `00159E88` | Particle_InitFlyFade | 2 | kind 13 init: sets the sin_cos_table pitch and yaw indexes, flips rot[0], sets timer and the colour step over the fade span |
| `00159F58` | Particle_UpdateFlyFade | 3 | The kind 13 update advances the particle along its yaw and pitch and fades the colour toward the end of its lifetime. |
| `0015A0F8` | enemy_act_b_part_track_init | 0 | inherited from the handover, not reviewed |
| `0015A148` | Particle_CycleModelParts | 2 | Update callback of particle kinds 14 and 17 (update table D_00330830; kind 14 init enemy_act_b_part_track_init): every interval frames finds the active model part (item_w44_c_find_active_part, state 1) and renumbers the part states so the next part becomes active; ends the particle when none is |
| `0015A228` | enemy_act_b_spin_init | 0 | inherited from the handover, not reviewed |
| `0015A2A8` | Particle_UpdateSwell | 2 | kind 15 update (D_00330830[15]); grows scale[1] below 64 by an accelerating step, rolls rot[2] with the wrap, and fades the colour |
| `0015A440` | Particle_InitSpinGrow | 2 | kind 16 init: growth per frame from scale[0] to scale[1] over the duration, timer, colour step |
| `0015A4F0` | Particle_UpdateGrowRoll | 2 | kind 16 update (D_00330830[16]); grows scale per axis_flags, snaps behind the player on bit 4, rolls rot[2] with the wrap and fades the colour |
| `0015A6E0` | Particle_InitPartCycleFlipPitch | 2 | The kind 17 initialiser sets the part cycle timer, deactivates the particle if there is no active part and otherwise negates its pitch. |
| `0015A7F8` | enemy_act_b_noop | 0 | inherited from the handover, not reviewed |
| `0015A800` | Particle_InitGrowTumble | 2 | Init callback of particle kind 18 (init table D_00330738): grow per frame from scale[0] to scale[1] over the duration, pitch flipped, colour step over the fade span; its update spins all three angles |
| `0015A8B8` | Particle_UpdateGrowTumble | 2 | Update callback of particle kind 18 (update table D_00330830): grows on the axes axis_flags leaves free, adds spin[0..2] to rot[0..2] with the angle wrap, colour fade |
| `0015AB28` | enemy_act_b_ember_start | 0 | inherited from the handover, not reviewed |
| `0015AB40` | Particle_UpdateJitterFall | 2 | kind 19 update: each frame puts the particle at a random point within radius of a centre on x and z, drops it by a growing fall speed, optionally rolls it at random, and ends it below the floor height or when a scale shrinks below zero |
| `0015ACF8` | Particle_InitFlyGrow | 2 | kind 20 init: pitch and yaw indexes, growth per frame from scale[0] to scale[1], timer, colour step |
| `0015AE00` | Particle_UpdateFlyGrow | 3 | The kinds 20 and 21 update advances the particle along its heading, increases its scale, rolls it and fades the colour. |
| `0015B070` | Particle_InitFlyGrowFlipPitch | 2 | Init callback of particle kind 21 (init table D_00330738): Particle_InitFlyGrow with sub_state 0 and rot[0] negated after pitch_idx is taken from it |
| `0015B178` | enemy_w44_i_noop | 0 | inherited from the handover, not reviewed |
| `0015B180` | Particle_InitRingBurst | 2 | Sets up the ring-burst work that Particle_UpdateRingBurst reads each frame: the pitch from rot[0], the radius and its growth over the duration, and the colour step per frame. |
| `0015B250` | Particle_UpdateRingBurst | 2 | Per-frame update of the ring-burst particle that Particle_InitRingBurst sets up: grows the radius, steps the colour, faces the camera and spawns eight particles of its spawn_kind around the ring. |
| `0015B638` | enemy_w39_a_activate_timer_a | 0 | inherited from the handover, not reviewed |
| `0015B650` | enemy_w39_a_steer_orbit_step | 0 | inherited from the handover, not reviewed |
| `0015B7D0` | enemy_w39_a_noop_a | 0 | inherited from the handover, not reviewed |
| `0015B7D8` | enemy_w39_a_noop_b | 0 | inherited from the handover, not reviewed |
| `0015B7E0` | enemy_w39_a_activate_timer_b | 0 | inherited from the handover, not reviewed |
| `0015B7F8` | Particle_CircleCamera | 2 | kind 25 update: adds the turn change to the turn and the turn to the angle, wraps the angle to -PI..PI and places the particle at radius around the camera on that angle |
| `0015B8C8` | enemy_w39_a_noop_c | 0 | inherited from the handover, not reviewed |
| `0015B8D0` | enemy_w39_a_noop_d | 0 | inherited from the handover, not reviewed |
| `0015B8D8` | Particle_InitScatter | 2 | kind 27 init: start height, delayed timer, launch velocity from speed, pitch and yaw, colour step |
| `0015BA28` | enemy_w39_a_step_scatter | 0 | inherited from the handover, not reviewed |
| `0015BAA8` | Particle_InitChain | 2 | init callback of particle kind 28, whose update spawns kind 28 again one segment further along the stored pitch with segments_left - 1; it saves the pitch and sets the turn window |
| `0015BAE0` | Particle_UpdateChain | 2 | kind 28 update: on the last frame while segments_left > 0 it picks a turn, spawns kind 28 again one segment length further along pitch and yaw with segments_left - 1, sometimes twice; afterwards it fades the colour over the last 30 frames |
| `0015BE00` | Particle_PickChainTurn | 2 | draws the next segment pitch and yaw of a chain particle within the spread, wraps them to -PI..PI and pulls a turn inside the turn window halfway back to the previous angle; called by the chain update before it spawns the next segment |
| `0015C020` | Particle_InitDrop | 2 | init callback of particle kind 29: clears the frame count and sets the horizontal velocity from speed, pitch and yaw; its update falls to the floor height and spawns the burst |
| `0015C0E0` | Particle_UpdateDrop | 2 | update callback of particle kind 29 (Particle_InitDrop sets its velocity): falls by that velocity and, past the floor height, spawns spell 0x26 and a splash particle, then fades the colour |
| `0015C510` | enemy_act_a_init_fall_fade | 0 | inherited from the handover, not reviewed |
| `0015C5E0` | enemy_act_a_update_fall_fade | 0 | inherited from the handover, not reviewed |
| `0015C6C0` | enemy_act_a_init_scale_pulse | 0 | inherited from the handover, not reviewed |
| `0015C700` | Particle_UpdateGrowRise | 2 | Update callback of particle kind 31 (update table D_00330830; init enemy_act_a_init_scale_pulse sets rise = rise_start and rise_decay = rise_start / (duration / 2)): grows scale x/z by grow and scale y by rise, then lowers rise by rise_decay |
| `0015C740` | enemy_act_a_init_bounce_fade | 0 | inherited from the handover, not reviewed |
| `0015C818` | Particle_UpdateBounceFade | 2 | Update callback of particle kind 32 (update table D_00330830): moves by its velocity under gravity, shrinks, bounces at floor_y (halves vel x/z, -1/4 vel y) and restarts the fade on each bounce up to max_bounces, colour fade |
| `0015CB00` | Particle_InitBounce | 2 | kind 33 init: clears the bounce count, launch velocity from speed, pitch and yaw, optional quarter turn |
| `0015CBF8` | Particle_UpdateBounce | 2 | Update callback of particle kind 33 (update table D_00330830; init Particle_InitBounce): falls by its velocity under gravity, shrinks, bounces at floor_y up to max_bounces, turns to face its velocity (enemy_act_a_orient_from_vel) and steps the colour fade |
| `0015CDB8` | enemy_act_a_orient_from_vel | 0 | inherited from the handover, not reviewed |
| `0015CE60` | Particle_StepColorFade | 2 | Called by the kind 33 update: adds colour_step clamped at 255 while timer > fade_start; at fade_start sets colour_step = colour / fade_start (and clears flags bit 0x10 unless the model render flag bit 0 is set); afterwards subtracts it clamped at 0 |
| `0015CFA8` | Particle_InitArc | 2 | kind 34 init: velocity from speed and the sines and cosines of rot[0] and rot[1], timer |
| `0015D038` | Particle_UpdateArc | 2 | Update callback of particle kind 34 (init Particle_InitArc): adds gravity 0.294 to the velocity, moves by it and runs the colour fade of Particle_StepColorFade inline |
| `0015D210` | item_w44_g_enable_effect_timer | 0 | inherited from the handover, not reviewed |
| `0015D240` | item_w44_g_reset_effect_timer | 0 | inherited from the handover, not reviewed |
| `0015D250` | item_w44_g_disable_effect_timer | 0 | inherited from the handover, not reviewed |
| `0015D280` | mapobj_act_b_noop_a | 0 | inherited from the handover, not reviewed |
| `0015D288` | Particle_InitScalePulse | 2 | Init callback of particle kind 37 (kind init table): sets base = scale[1], amplitude = half of scale[0] - scale[1], the pair Particle_UpdateScalePulse swings the scale with |
| `0015D2E0` | Particle_UpdateScalePulse | 3 | Sets scale[0..2] to base + amplitude * sin(2 pi * (frame counter mod period) / period) |
| `0015D3E0` | mapobj_act_b_noop_b | 0 | inherited from the handover, not reviewed |
| `0015D3E8` | mapobj_act_b_drift_fade_init | 0 | inherited from the handover, not reviewed |
| `0015D480` | Particle_UpdateDriftFade | 2 | Update callback of particle kind 39 (init mapobj_act_b_drift_fade_init): fades the colour over the timer, raises alpha by 4 up to the start alpha the init kept, slows the velocity by 0.99, pushes it by D_0034C310 and a rise of 0.016, moves and grows |
| `0015D600` | mapobj_act_b_sphere_orbit_init | 0 | inherited from the handover, not reviewed |
| `0015D6A0` | mapobj_act_b_sphere_orbit_update | 0 | inherited from the handover, not reviewed |
| `0015D7C0` | mapobj_act_b_spiral_rise_init_a | 0 | inherited from the handover, not reviewed |
| `0015D858` | mapobj_act_b_spiral_rise_update_a | 0 | inherited from the handover, not reviewed |
| `0015DA68` | mapobj_act_b_spiral_rise_init_b | 0 | inherited from the handover, not reviewed |
| `0015DB38` | Particle_UpdateSpiralRise | 2 | Update callback of particle kind 42 (init mapobj_act_b_spiral_rise_init_b): turns around a centre or the camera at a radius that grows, rises, fades the colour over the timer and steps the scale (in thousandths) before or after scale_delay |
| `0015DDB8` | mapobj_act_b_bounce_init | 0 | inherited from the handover, not reviewed |
| `0015DE00` | Particle_UpdateArcBolt | 2 | Kind 43 entry of the particle update table D_00330830; on the ParticleWorkArcBolt spawn frame it spawns the next bolt segment from the row table and possibly one branch |
| `0015E118` | mapobj_act_a_spawn_burst | 0 | inherited from the handover, not reviewed |
| `0015E2C0` | mapobj_act_a_steer_toward | 0 | inherited from the handover, not reviewed |
| `0015E4B8` | mapobj_act_a_offset_orbit_pos | 0 | inherited from the handover, not reviewed |
| `0015E628` | mapobj_act_a_init_fade_on | 0 | inherited from the handover, not reviewed |
| `0015E728` | Particle_UpdateSink | 2 | kinds 44/45 update (D_00330830[44], [45]); moves along yaw_idx, calls mapobj_act_a_update_height (pos[1] = base_y - sink * scale[1]), spins, grows and fades |
| `0015E968` | mapobj_act_a_update_height | 0 | inherited from the handover, not reviewed |
| `0015E988` | mapobj_act_a_init_fade_off | 0 | inherited from the handover, not reviewed |
| `0015EA88` | mapobj_act_a_noop | 0 | inherited from the handover, not reviewed |
| `0015EA90` | Particle_InitGlide | 2 | Init callback of particle kind 46: growth per frame from scale[0] to scale[1] over the duration, colour step over duration - fade_start, yaw_idx from the heading |
| `0015EB70` | Particle_UpdateGlide | 2 | Update callback of particle kind 46: moves along yaw_idx at a speed that changes by accel, grows on the axes axis_flags leaves free and runs the colour fade unless flags bit 0 |
| `0015ED58` | Particle_InitVortex | 2 | kind 47 init (D_00330738[47]); the update mapobj_act_a_update_vortex runs the vortex states D_00330928 from duration 0, which it sets |
| `0015EF70` | mapobj_act_a_update_vortex | 0 | inherited from the handover, not reviewed |
| `0015F000` | Particle_RaiseVortex | 2 | vortex state 0 (D_00330928[0], kind 47): flies in along the spawn angles while rising, slows above -250 and aims at the centre D_00354DD0 before setting state 1 |
| `0015F1A0` | mapobj_act_a_vortex_hover | 0 | inherited from the handover, not reviewed |
| `0015F2B0` | Particle_LiftVortex | 2 | vortex state 2 (D_00330928[2], kind 47): spins up round the centre D_00354DD0 while the radius shrinks by 0.92 a frame and the vortex rises to -140, then sets state 3 |
| `0015F408` | Particle_BurstVortex | 2 | vortex state 3 (D_00330928[3], kind 47, after Particle_LiftVortex sets it): spawns one or two flash particles in the palette of the vortex magic |
| `0015F868` | item_w44_g_init_orb_slot | 0 | inherited from the handover, not reviewed |
| `0015F880` | effect_emit_c_orb_slot_update | 0 | inherited from the handover, not reviewed |
| `0015F958` | Particle_GatherOrbGroups | 2 | The first orb phase moves the two groups of three slots toward separate points at a common descending height before changing phase. |
| `0015FD28` | Particle_MergeOrbGroups | 2 | The next orb phase gathers both groups at the centre and creates the coloured glow particles as they converge. |
| `001602A0` | effect_emit_c_beam_init | 0 | inherited from the handover, not reviewed |
| `00160348` | Particle_UpdateBeamDrift | 1 | Update callback of particle kind 49 (init effect_emit_c_beam_init): the same body as Particle_UpdateDriftFade in a unit of its own |
| `001604C8` | Particle_InitBolt | 2 | Init callback of particle kind 50: keeps the starting pitch, negates rot[0], counts the segment, wraps the follow-up kind row to 0..2 and sets the timer to duration + 30 (the update spawns the next segment at timer - 30) |
| `00160518` | Particle_UpdateBolt | 2 | Kind 50 entry of the particle update table D_00330830 (Particle_InitBolt is its init); fades the palette colour in its last 30 frames and on the ParticleWorkBolt spawn frame spawns the next segment and possibly one branch |
| `00160AE8` | Particle_SteerBoltToTarget | 2 | Called by the kind 50 update: turns rot toward the target by up to PI (func_00162A40), adds a random jitter that grows with the distance, and returns 1 (clearing the spawn bits of mode) once the target is within 50 * scale[2] or max_segments is passed |
| `00160CE0` | Particle_PickBoltBranchTarget | 2 | Called by the kind 50 update before a branch segment: puts the spawn target in effect_particle_extra at 0.75 of the distance to the target, at a random yaw and a pitch redrawn until it lies between -135 and -45 degrees |
| `00160F28` | Particle_InitMoveInOut | 2 | Init callback of particle kind 51: speed per frame over duration, velocity along rot[0], the start moved out by duration frames of it, timer = 2 * duration + hold |
| `00161010` | Particle_UpdateMoveInOut | 2 | Update callback of particle kind 51: moves back by the velocity while more than duration + hold frames are left and out again once fewer than duration are left |
| `001610B0` | effect_emit_c_glow_init | 0 | inherited from the handover, not reviewed |
| `00161160` | effect_fx_sprite_expand_update | 0 | inherited from the handover, not reviewed |
| `001611B0` | Particle_InitCenteredGlow | 2 | kind 53 init (D_00330738[53]); sets the quad corners around the centre it keeps in scale[2..3] and the colour step to the target over life - fade_start, as effect_fx_glow_b_init |
| `00161328` | Particle_UpdateCenteredGlow | 2 | kind 53 update (D_00330830[53]); rises the centre, re-places the quad corners around it and fades the colour as Particle_UpdateGlowRise |
| `00161568` | effect_fx_glow_b_init | 0 | inherited from the handover, not reviewed |
| `00161680` | Particle_UpdateGlowRise | 2 | Update callback of particle kind 54 (init effect_fx_glow_b_init): jitters x around center_x, grows scale[0] by scale[1], raises the glow by an accumulating rise, keeps rot[0..1] as its far corner and fades the colour in until fade_start and out after unless flags bit 0 |
| `00161898` | Particle_InitToss | 2 | Init callback of particle kind 55: sets pitch_idx/yaw_idx from rot[0..1] and the launch velocity speed * direction that Particle_UpdateToss moves it by |
| `00161968` | Particle_UpdateToss | 2 | Update callback of kind 55: moves by the velocity, adds gravity (thousandths of 0.294) to it, shrinks the scale to zero, fades the colour in until fade_start and out after |
| `00161BC0` | Particle_InitOrientedToss | 2 | Init callback of particle kind 56: launch velocity as Particle_InitToss, then a quarter turn on rot[0] unless flags bit 8 and rot[0] negated; the kind 56 update falls like Particle_UpdateToss and turns the particle along its velocity (effect_fx_orient_from_vel) |
| `00161CB8` | Particle_UpdateFadingToss | 2 | the toss kind step (ParticleWorkToss): moves by vel, gravity on vel[1], shrinks the scale, orients to the velocity, then Particle_FadeColorInOut |
| `00161E00` | Particle_OrientToVelocity | 2 | sets rot from the toss velocity (yaw atan2 x/z, pitch atan2 -y/xz) plus a quarter turn unless flag 0x100 |
| `00161EA8` | Particle_FadeColorInOut | 2 | Raises colour by color_step toward 255 while the timer is above fade_start, then sets color_step to colour / fade_start and lowers colour toward 0; called by the toss kind update. |
| `00161FC8` | Particle_InitFlyDrop | 2 | Init callback of a particle kind in the kind init table (D_00330738): sets the launch velocity from speed, pitch and yaw, and a timer of flight + hold + fall; the update (func_00162108) flies, hangs, then drops it to the floor. |
| `00162108` | Particle_UpdateFlyDrop | 2 | Update callback of the Particle_InitFlyDrop kind (D_00330830): flies while the timer is above duration + fade_start, hangs, then slows the velocity to a third and falls via Particle_FlyDropFall. |
| `001621A8` | Particle_InitArcBolt | 2 | Init callback paired in the kind tables with effect_fx_arc_update: keeps the spawn pitch for the bolt the update emits and turns rot[0] around. |
| `001621E0` | effect_fx_arc_update | 0 | inherited from the handover, not reviewed |
| `001624A0` | Particle_SteerArcBolt | 2 | Twin of mapobj_act_a_steer_toward: turns the arc bolt angles toward the target via func_00162A40 with a jitter scaled by distance over speed, returns 1 within 50 x scale[2] or past max_steps; effect_fx_arc_update calls it before spawning the next segment. |
| `00162698` | effect_fx_float_ember_init | 0 | inherited from the handover, not reviewed |
| `001627A0` | Particle_UpdateFloatEmber | 3 | The particle update table pairs this with the floating ember initialiser. It applies sinusoidal drift, accelerates the rise and fades the colour at both ends of the lifetime. |
| `00162940` | effect_fx_noop_a | 0 | inherited from the handover, not reviewed |
| `00162948` | effect_fx_noop_b | 0 | inherited from the handover, not reviewed |
| `00162950` | effect_fx_noop_c | 0 | inherited from the handover, not reviewed |
| `00162958` | effect_fx_noop_d | 0 | inherited from the handover, not reviewed |
| `00162960` | effect_fx_snap_behind_player | 0 | inherited from the handover, not reviewed |
| `00162A40` | Effect_TurnToward | 3 | Takes the pitch and yaw toward target from Effect_AimAngles and turns rot[0] and rot[1] toward them by at most max_angle per call, wrapping each into -PI..PI. |
| `00162BF8` | Effect_AimAngles | 3 | Writes the pitch atan2f(-(dy), sqrtf(dx*dx + dz*dz)) and the yaw atan2f(-dx, -dz) of the direction from one point to another. |
| `00162CB8` | item_w44_c_copy_block64 | 0 | inherited from the handover, not reviewed |
| `00162D40` | Model_FindActivePart | 3 | The part cycle and tracking initialisers use this search for the first bone marked one, with 9999 indicating no active part. |
| `00162D80` | Model_NumberParts | 3 | Tests the existing bone markers for a valid sequence and assigns the part indices when at least two markers are zero. |
| `00162E28` | Particle_ScatterBurst | 2 | End step of the scatter kind when its mode is set (enemy_w39_a_step_scatter): spawns four kind 0x12/0x21 particles along its pitch and yaw, shrinking with distance, then sets the timer to 1. |
| `00163158` | Particle_ScatterFall | 2 | End step of the scatter kind when its mode is clear: moves by the velocity under gravity, bounces at start_y and fades the colour in toward 255 then out after fade_start. |
| `00163300` | item_w44_c_aim_effect_xz | 0 | inherited from the handover, not reviewed |
| `00163368` | ForgeOrb_SpawnLink | 3 | The forge orb gathering routines supply two positions and the function spawns a blue beam for a gap of at least 30 units. |
| `001634A0` | Particle_FlyDropMove | 2 | Moves the particle by minus its velocity; the fly phase of Particle_UpdateFlyDrop. |
| `001634D8` | Particle_FlyDropFall | 2 | Moves by the velocity, adds gravity to vel[1], damps the spin, bounces at floor_y (halves vel x/z, -1/4 vel y) and fades the colour to 0; the fall phase of Particle_UpdateFlyDrop. |
| `001635E0` | item_w29_c_load_stage_data | 0 | inherited from the handover, not reviewed |
| `001635F8` | item_w29_c_init_stage_model | 0 | inherited from the handover, not reviewed |
| `001636A0` | Sound_LoadEffectVoiceBank | 3 | The boot and audio reset paths read archive entry 2, upload its voice bank and retain the driver handle for sound effects. |
| `00163790` | Sound_LoadStageSeVoice | 2 | loads voice 5 from the stage header sound banks 0/1 into bgm_driver_state, sets the GameWork load-failed flag on error, resends and frees the samples |
| `00163840` | Sound_LoadStageBgm | 2 | loads the stage BGM voice (banks 2/3) and its one or four sequences into bgm_driver_state, mode 2 for four stage kinds |
| `00163A58` | Sound_FreeStageBanks | 2 | Frees the BGM sequences, the BGM and stage sound effect voice banks that Sound_LoadStageBgm and Sound_LoadStageSeVoice of the same unit load, and resets the BGM state |
| `00163C08` | Sound_FreeExtraVoiceAndReset | 0 | inherited from the handover, not reviewed |
| `00163C68` | Sound_FadeOutAndStopAll | 0 | inherited from the handover, not reviewed |
| `00163CA8` | Sound_UpdateBgm | 2 | per frame: steps the BGM fade, and when the sequence ends picks the next slot (day/evening/night/morning by game_clock_state.hour in mode 1, alternating in mode 2) and plays it |
| `00163E50` | Sound_StepBgmSlot | 2 | body: stops the playing BGM sequence and starts another slot: mode 1 steps the four slots by step (wrapping), mode 2 toggles its two slots, mode 0 restarts the current one |
| `00163FC8` | Sound_InitAudioSystem | 0 | inherited from the handover, not reviewed |
| `00164068` | Sound_InitAudioNoReverb | 1 | Initialises the sound driver, sound effect slots and BGM state like Sound_InitAudioSystem but adds no reverb; no direct callers |
| `001640C8` | Sound_StepAndPollBgm | 0 | inherited from the handover, not reviewed |
| `00164120` | Sound_ApplyBgmVolume | 2 | sets bgm_driver_state volume from the BGM volume option (x4 - 1) less 4 per fade step, min 1, and sends it to the playing sequence |
| `00164220` | Sound_BeginBgmFadeOut | 0 | inherited from the handover, not reviewed |
| `00164240` | Sound_FreeStageBgm | 2 | Frees the BGM sequences and BGM voice bank and resets the BGM state; both callers then queue and load a new BGM pack |
| `00164378` | Sound_QueueBgmPack | 0 | inherited from the handover, not reviewed |
| `00164398` | sound_w41_i_step_load_bgm_pack | 0 | inherited from the handover, not reviewed |
| `00164760` | Sound_ResetSpuAndReinit | 0 | inherited from the handover, not reviewed |
| `00164868` | Sound_PlayStreamedChunk | 0 | inherited from the handover, not reviewed |
| `00164890` | Sound_StartStreamSlot | 0 | inherited from the handover, not reviewed |
| `00164928` | sound_ops_a_remote_stream_cmd | 0 | inherited from the handover, not reviewed |
| `00164948` | Sound_ResumeStream | 0 | inherited from the handover, not reviewed |
| `00164960` | Sound_StopStream | 0 | inherited from the handover, not reviewed |
| `001649A0` | Sound_InitSePointers | 0 | inherited from the handover, not reviewed |
| `001649C0` | Sound_ClearSeVoiceSlots | 0 | inherited from the handover, not reviewed |
| `001649F8` | Sound_UpdateSeVoices | 2 | per frame over se_voice_slots: ends one-shots after 10 frames, keeps 3D voices volume/pan/bend from Sound_ComputeSpatialMix (note on, controls, note off), fades state-100 voices by 4 |
| `00164C08` | Sound_ForceFadeAllSeVoices | 0 | inherited from the handover, not reviewed |
| `00164C50` | Sound_StopAllSeVoices | 0 | inherited from the handover, not reviewed |
| `00164CA0` | Sound_StartSeVoice | 2 | Every sound effect play call fills se_voice_scratch_ptr and returns its result; maps the id through StageControl.se_map, takes a free se_voice_slots entry and keys the note with SoundDriver_NoteOn (returns the slot or an error code 0x50-0x54). |
| `00165018` | Sound_ScaleSeVolume | 0 | inherited from the handover, not reviewed |
| `00165080` | Sound_StopOrFadeSeSlot | 0 | inherited from the handover, not reviewed |
| `001650E8` | sound_ops_a_play_se_simple | 0 | inherited from the handover, not reviewed |
| `00165128` | sound_ops_a_play_se_loop | 0 | inherited from the handover, not reviewed |
| `00165170` | sound_ops_a_play_se_3d | 0 | inherited from the handover, not reviewed |
| `001651C0` | sound_ops_a_play_se_3d_loop | 0 | inherited from the handover, not reviewed |
| `00165218` | Sound_PlaySeAtPoint | 2 | fills se_voice_scratch_ptr as a 3D sound effect (state 1) at a given point and range with no position pointer, program 60 by default, then starts it |
| `00165280` | Sound_PlaySeLoopAtPoint | 2 | as Sound_PlaySeAtPoint with state 2 and the loop flag set, like sound_ops_a_play_se_3d_loop |
| `001652E8` | sound_ops_a_set_se_pos | 0 | inherited from the handover, not reviewed |
| `00165340` | ring_update_prompt_param | 0 | inherited from the handover, not reviewed |
| `00165388` | ring_format_item_code | 0 | inherited from the handover, not reviewed |
| `001653E0` | Ui_InitImageTable | 2 | Points the 128 UI image header pointers at common archive entry 1 and the image data pointer past them; Texture_UploadUiPage uploads image N and its CLUT from those offsets |
| `00165420` | RingMenu_Init | 2 | Sets ring_menu_work to the start state of the given mode, resets the menu cursor, sums the learned magic levels, clears the equip slots and the ring menu buffer it is given and points ring_menu_list_entries into it |
| `00165580` | RingMenu_Update | 2 | Calls the ring_menu_state_handlers entry for ring_menu_work.state each frame, draws the menu prompts and counts frames while the result is not negative, returns ring_menu_work.result |
| `00165670` | ring_draw_menu_prompts | 0 | inherited from the handover, not reviewed |
| `00165B48` | RingMenu_BuildCategoryList | 2 | Fills ring_menu_list_entries with the owned rings whose RingDef.unk_06 equals the given category, the count reduced by the copies in game_work_state.equipped_rings when asked; same list layout as ring_build_owned_list |
| `00165CA0` | ring_build_owned_list | 0 | inherited from the handover, not reviewed |
| `00165D68` | sound_w47_e_build_item_list | 0 | inherited from the handover, not reviewed |
| `00165E08` | ring_build_magic_list | 0 | inherited from the handover, not reviewed |
| `00165EA8` | sound_w49_a_build_ring_list | 0 | inherited from the handover, not reviewed |
| `00165F68` | ring_build_shop_list | 0 | inherited from the handover, not reviewed |
| `00166130` | ring_build_magic_menu_entries | 0 | inherited from the handover, not reviewed |
| `00166260` | RingMenu_FormatEquippedLabels | 3 | fills the labels of list menus 2 and 3 with the names of the ten equipped rings (game_work_state.equipped_rings, spell_entry_table names), empty when the slot is free |
| `00166370` | ring_format_accessory_name | 0 | inherited from the handover, not reviewed |
| `001663D0` | ring_clear_menu_selection | 0 | inherited from the handover, not reviewed |
| `00166410` | Texture_UploadUiPage | 3 | Reads a UI image header and uploads both its indexed pixels and its 16 by 16 palette, substituting default VRAM addresses for zero arguments. |
| `001665C0` | Texture_UploadStagePage | 2 | uploads 256x256 8-bit page number page of the stage asset buffer (0x10000 bytes each after 0x800) to VRAM 0x2640 and its 16x16 palette (0x400 bytes each at the start) to 0x3C40, waiting for each transfer |
| `001666D8` | ring_upload_64x64_texture | 0 | inherited from the handover, not reviewed |
| `00166788` | ring_upload_256x64_texture | 0 | inherited from the handover, not reviewed |
| `00166838` | ring_load_category_desc | 0 | inherited from the handover, not reviewed |
| `001668A8` | ring_load_ring_desc | 0 | inherited from the handover, not reviewed |
| `001668E0` | ring_load_magic_desc | 0 | inherited from the handover, not reviewed |
| `00166900` | UiPanel_DrawBackground | 1 | Draws UI image 3 stretched over the given rectangle with the given grey level; called by the menu screens before their contents |
| `00166A60` | RingMenu_GetCategory | 2 | RingMenu_BuildCategoryList assigns the result for each owned ring ID to the category field of its menu entry. |
| `00166AE8` | item_act_a_get_item_tier | 0 | inherited from the handover, not reviewed |
| `00166CD0` | Menu_DrawScreenBorder | 3 | Draws four mirrored corner sprites and four connecting strips around the full 640 by 224 menu screen. |
| `001671A0` | item_act_a_draw_window_title | 0 | inherited from the handover, not reviewed |
| `001672D8` | item_act_a_draw_category_label | 0 | inherited from the handover, not reviewed |
| `00167410` | Menu_DrawPressureGauge | 2 | The options screen passes the saved pressure level to this function to draw a backing strip and one more segment than the zero-based level. |
| `001676C0` | item_act_a_draw_all_category_icons | 0 | inherited from the handover, not reviewed |
| `00167858` | item_act_a_draw_category_icon | 0 | inherited from the handover, not reviewed |
| `00167998` | item_act_a_draw_item_icon | 0 | inherited from the handover, not reviewed |
| `00167B20` | UiPanel_DrawFrame | 3 | Draws a shaded panel background followed by four mirrored corners and four edges using UI texture pages 0x14 to 0x16. |
| `001680F0` | MenuCursor_Draw | 2 | Steps item_cursor_interp into menu_cursor_x/y while it runs, draws the eight-by-eight frame animation of UI image 7 at the cursor and records the drawn position |
| `00168328` | item_act_a_set_cursor_target | 0 | inherited from the handover, not reviewed |
| `00168358` | item_act_a_move_cursor_to_slot | 0 | inherited from the handover, not reviewed |
| `001683B0` | MenuBar_DrawShaded | 3 | Uses the requested shade on all three colour channels for two caps and a stretched centre, choosing the texture page by highlight state. |
| `001686A8` | MenuBar_DrawStyled | 2 | Draws a bar from three sprites (left cap, a middle stretched to width, right cap) with texture 4, 0x27 or 0x28 by style; the menu screens draw their option and title boxes with it. |
| `001689C0` | MenuText_DrawString | 3 | Scans the string for glyphs in the menu font table, handles spaces and the narrow spacing marker, and draws one textured rectangle per glyph. |
| `00168CD8` | StatusPanel_DrawStatBadge | 2 | Draws the 16x8 badge image 11 + stat index (indices 1 and 3 swapped) at (x, y); StatusPanel_DrawAttributes calls it for the seven stat rows of the status panel |
| `00168E28` | SoundMenu_DrawOutputChoices | 2 | The sound screen supplies the stereo and mono alpha levels to this pair of texture page 5 labels. |
| `00169020` | StatusPanel_DrawStats | 3 | Draws the player name, ~LEVEL, H P, M P, EXP and NEXT labels with the values of game_work_state (level, cur/max hp and mp, exp, next_exp) in the status panel frame |
| `00169480` | StatusPanel_PickStatColor | 2 | Returns text colour 0, 1 or 2 for a positive, zero or negative value; StatusPanel_DrawAttributes colours each stat value with it |
| `001694A0` | StatusPanel_DrawAttributes | 3 | Renders the health, magic, experience, equipped rings and element values on the player status screen. |
| `00169D28` | UiBorder_DrawHLine | 2 | Horizontal twin of UiBorder_DrawVLine: a strip of UI image 6 one pixel tall and width wide at (x, y); StatusPanel_DrawStats draws its separator lines with it |
| `00169E80` | UiBorder_DrawVLine | 2 | draws texture 0x16 as a 3-unit wide vertical strip from (pos_x, pos_y) down by height through Hud_DrawTexturedSprite in screen coordinates (0x6C0/0x790 origin), the vertical twin of sound_w49_i_draw_hline before it |
| `00169FC8` | StatusPanel_DrawClock | 2 | Prints the stage name, turns a sprite by the game hour, picks one of six time-of-day icons, pulses a bar and prints the day count with its ordinal suffix; the status screens call it at the top right. |
| `0016A808` | StatusPanel_DrawElementPowers | 2 | Prints each of the seven element names with its game_work_state.elem_power value and, when asked to preview, the ring_menu_buffer value with an arrow in colour 5 (higher) or 6 (lower). |
| `0016AE58` | UiOption_DrawChoice | 2 | draws the upper or lower half of UI image 0x34 (two stacked option words); func_00173A20 calls it in pairs at x 0x198/0x1F8 per option row, alpha 0x80 for the half matching the game_work_state option byte and 0x30 for the other |
| `0016AFB8` | McSave_DrawAccessIcon | 2 | callers: drawn every frame of the memory card unformat loop of the title sequence and on the save data screen; body: a turning four-corner diamond (sinf/cosf of four quarter angles) above a pulsing bar |
| `0016B438` | effect_emit_a_draw_element_icon | 0 | inherited from the handover, not reviewed |
| `0016B5D8` | effect_emit_a_noop | 0 | inherited from the handover, not reviewed |
| `0016B5E8` | ListMenu_Open | 2 | Sets the list menu state to 1 with the given selection, resets every entry to the start position and sends the cursor to the selected entry; effect_emit_a_close_menu beside it sets the state back to 0 |
| `0016B6C8` | effect_emit_a_close_menu | 0 | inherited from the handover, not reviewed |
| `0016B6F0` | ListMenu_Update | 3 | Animates the open and close of one effect_config_menus list menu, draws its rows, and returns its event (8 on cancel, 0x100 + item on confirm, 0x200 + item on a cursor move). |
| `0016BFB0` | item_w28_i_draw_item_preview | 0 | inherited from the handover, not reviewed |
| `0016C2D8` | StatusPanel_DrawEntryDetails | 3 | The four menu kinds select an icon, name and description, with a spell cost or magic level when applicable. |
| `0016CA38` | item_act_c_reset_list_menu | 0 | inherited from the handover, not reviewed |
| `0016CAC0` | RingMenu_UpdateItemList | 3 | The ring and shop screens pass their item lists here for scrolling, drawing, changing quantities and handling confirmation or cancellation. |
| `0016D7A8` | SoundMenu_DrawVolumeBar | 3 | The sound menu passes one of the two volume levels to scale the fill and select a frame for each slider. |
| `0016DA60` | RingMenu_DrawRingDetails | 3 | Draws the ring name, indexed type label, MP cost and elemental values on the ring collection screen. |
| `0016DFF8` | StatusPanel_DrawElementRow | 3 | Draws seven stat badges and formats each supplied elemental power with its colour and signed value. |
| `0016E368` | item_act_c_upload_slot_icon | 0 | inherited from the handover, not reviewed |
| `0016E390` | item_act_c_clear_ring_slots | 0 | inherited from the handover, not reviewed |
| `0016E3C8` | item_act_d_reset_menu_slots | 0 | inherited from the handover, not reviewed |
| `0016E408` | item_act_d_draw_page_tabs | 0 | inherited from the handover, not reviewed |
| `0016EBF8` | RingMenu_UpdateTrioForge | 3 | The first crafting screen chooses a ring, requires a gem in each group of three and passes the six slots to RingForge_RollFromTrios. |
| `0016FD70` | RingMenu_UpdatePoolForge | 3 | The second crafting screen accepts a gem in any slot and rolls the result with RingForge_RollFromPool. |
| `00170D18` | RingMenu_UpdateCollection | 3 | The collection screen handles grid navigation and switches between ring entries and RingMenu_DrawRingDetails. |
| `001717A8` | item_act_d_close_ring_menu | 0 | inherited from the handover, not reviewed |
| `00171880` | RingMenu_UpdateMainList | 2 | opens list menu 0 and turns its five choices into the sub-menu states (lists 5, 1, 4), choice 9 closes |
| `00171AA8` | RingMenu_UpdateEquipList | 2 | runs list menu 1 and leaves for the equipped-ring labels (RingMenu_FormatEquippedLabels) or the accessory name screen |
| `00172390` | RingMenu_UpdateAccessoryEquip | 3 | The ring menu calls this handler in state 15 to select an accessory, load the equipped model and update elemental power. |
| `001727D0` | StatusMenu_ShowDetail | 2 | draws the Status Detail title bar and slides the detail page (StatusPanel_DrawAttributes) in and out until cancel |
| `001729E0` | item_act_e_menu_top | 0 | inherited from the handover, not reviewed |
| `00172C20` | item_act_e_menu_sub | 0 | inherited from the handover, not reviewed |
| `00172E30` | ItemsMenu_Update | 2 | draws the Items title, builds the list with sound_w47_e_build_item_list, sets the quick-use item and posts item_use_request |
| `001731F0` | RingsMenu_Update | 2 | draws the Rings title, lists ring_build_owned_list entries by spell_entry_table name and shows the element panel |
| `001734F8` | MagGemMenu_Update | 2 | draws the Mag Gems title, builds the list with ring_build_magic_list and shows the picked gem description |
| `00173738` | WeaponsMenu_Update | 2 | draws the Weapons title, lists sound_w49_a_build_ring_list(0) entries by ring_info_table name and shows the element panel |
| `00173A20` | OptionsMenu_Update | 3 | Draws the Options screen: walk effect, vibration, analog buttons and sensitivity, ring display, gauge visibility. |
| `001741C8` | SoundMenu_Update | 3 | Draws the Sound Settings screen: stereo/mono output and the BGM and sound-effect volume bars. |
| `001746C0` | ControllerMenu_Update | 3 | Draws the Controller Configuration screen: shows the button_config option name with left/right arrows, steps game_work_state.button_config with the pad and returns to the ring menu on cancel. |
| `001748E0` | LoadMenu_PickCard | 2 | draws the Load Data title, opens list menu 6 and stores the chosen memory card port before switching to the load screen |
| `00174AD0` | LoadMenu_Run | 2 | draws Load Data - MEMORY CARD Slot N and runs McSave_InitWork(port, 1) / McSave_UpdateScreen |
| `00174C30` | SaveMenu_PickCard | 2 | draws the Save Data title, opens list menu 6 and stores the chosen memory card port before switching to the save screen |
| `00174DC0` | SaveMenu_Run | 2 | draws Save Data - MEMORY CARD Slot N and runs McSave_InitWork(port, 0) / McSave_UpdateScreen |
| `00174F08` | ShopMenu_Init | 2 | clears the ring menu buffer, records the shop index, builds the list with ring_build_shop_list and sets up the five-row name list |
| `001750F0` | ShopMenu_Run | 2 | Runs the gem shop screen state by state (lists the shop items, the gems owned, needed and selected, confirms the purchase); the load and save screens of the same unit are LoadMenu_Run and SaveMenu_Run. |
| `00175D38` | item_w44_h_poll_menu_choice | 0 | inherited from the handover, not reviewed |
| `00175D90` | item_w44_h_set_label_text | 0 | inherited from the handover, not reviewed |
| `00175DA8` | item_w44_h_format_label_text | 0 | inherited from the handover, not reviewed |
| `00175DD0` | item_w44_h_draw_panel_default | 0 | inherited from the handover, not reviewed |
| `00175DD8` | UiPanel_DrawFrameAtDepth | 3 | The save screens pass a depth for the corners and edges of this frame, which omits the background fill. |
| `00176370` | item_w44_h_clear_icon_flag | 0 | inherited from the handover, not reviewed |
| `00176378` | item_w44_h_set_icon_flag | 0 | inherited from the handover, not reviewed |
| `00176388` | item_w44_h_draw_footer_icons | 0 | inherited from the handover, not reviewed |
| `00176410` | item_act_g_draw_element_icon | 0 | inherited from the handover, not reviewed |
| `001766D0` | item_act_g_play_cancel_sfx | 0 | inherited from the handover, not reviewed |
| `001766E0` | item_act_g_reset_cd_req | 0 | inherited from the handover, not reviewed |
| `001766F8` | item_act_g_request_cd_read | 0 | inherited from the handover, not reviewed |
| `00176738` | item_act_g_poll_cd_read | 0 | inherited from the handover, not reviewed |
| `00176808` | item_act_g_noop_a | 0 | inherited from the handover, not reviewed |
| `00176810` | item_act_g_noop_b | 0 | inherited from the handover, not reviewed |
| `00176818` | item_act_g_interp_point | 0 | inherited from the handover, not reviewed |
| `001768F0` | Sound_ComputeSpatialMix | 3 | Combines distance attenuation with camera-relative pan and a pitch bend beyond 80 degrees for the sound effect voice mixer. |
| `00176A98` | RingCharge_Update | 3 | Counts the equipped ring charge up to its charge time (from the ring definition, scaled by mode flag 0x100) and keeps game_work ring_charge in percent; -1 while status 2 lasts |
| `00176BA0` | item_act_g_spawn_particles | 0 | inherited from the handover, not reviewed |
| `00176CE0` | item_act_g_init_particle_vel | 0 | inherited from the handover, not reviewed |
| `00176D90` | item_act_g_init_particle_scatter | 0 | inherited from the handover, not reviewed |
| `00176E78` | item_act_g_init_particle_drift | 0 | inherited from the handover, not reviewed |
| `00176F18` | item_w44_h_update_particles | 0 | inherited from the handover, not reviewed |
| `00176F98` | MenuParticle_StepDrift | 2 | Menu particle step callback (step table entries 0 and 3): adds the velocity to the position, damps x/z by 0.99, scales y by 1.01 and lowers the alpha by 2 |
| `00176FF8` | item_act_h_step_particle_lerp | 0 | inherited from the handover, not reviewed |
| `00177070` | item_act_h_step_particle_fall | 0 | inherited from the handover, not reviewed |
| `00177098` | MenuParticle_DrawAll | 2 | Walks the 0x800-entry menu particle pool, projects each active particle and writes its colour and screen position into a GIF point packet, retiring particles whose timer reached zero |
| `001772D0` | item_act_h_reset_font_state | 0 | inherited from the handover, not reviewed |
| `001772E8` | item_act_h_init_font_data | 0 | inherited from the handover, not reviewed |
| `00177350` | item_act_h_upload_glyph_tex | 0 | inherited from the handover, not reviewed |
| `00177480` | item_act_h_upload_small_glyph | 0 | inherited from the handover, not reviewed |
| `001775B0` | IconImage_Upload | 2 | uploads entry icon_id (0x7F means 0) of the icon image table as a 32x32 8-bit texture with its 16x16 palette and waits for each transfer; the quick-item icon drawer calls it with its icon id |
| `001776D8` | item_act_h_draw_text_fmt_a | 0 | inherited from the handover, not reviewed |
| `00177730` | item_act_h_draw_text_fmt_b | 0 | inherited from the handover, not reviewed |
| `00177788` | Hud_DrawSmallTextWithColor | 3 | The format prefixes the text with a small font selector and a three-digit hexadecimal colour before Hud_DrawText renders it. |
| `001777F0` | Hud_DrawSmallTextWithAlpha | 3 | The format prefixes the text with the alpha control digit and the small font selector before Hud_DrawText renders it. |
| `00177858` | Hud_DrawText | 3 | Draws ASCII or mapped double-byte glyphs with colour escapes and a small ASCII mode selected by control code 2. |
| `00178028` | Hud_DrawMessageText | 2 | HudMessage_Update calls this renderer for centred fading messages with additive blending and normal-width ASCII glyphs. |
| `00178700` | Hud_DrawTexturedSprite | 2 | MessageWindow_DrawFrame and menu callers use this two-vertex textured draw with an optional texture setup packet. |
| `001789C8` | MessageWindow_DrawFrame | 3 | MessageWindow_Update passes the opening height and style to this function, which draws three adjacent textured strips across the message window. |
| `00178C60` | Hud_DrawStatusGauges | 3 | Draws the threat indicator and HP, MP and ring charge gauges, including the animated drop from the previous HP value. |
| `00179A78` | item_act_f_set_digit_uv | 0 | inherited from the handover, not reviewed |
| `00179B30` | MessageWindow_DrawText | 2 | The message window calls this routine to interpret text, upload glyphs, choose colours and draw the cursor. |
| `0017A298` | RingSelectBar_Show | 2 | Restarts ring_select_bar.timer (0xB4, or 0xA4 when already shown) and syncs its slot with the selected ring, clearing the charge on a change |
| `0017A2E0` | RingSelectBar_Hide | 3 | Clears the ring bar timer and copies the currently selected ring slot from game work. |
| `0017A300` | RingSelectBar_Draw | 3 | Centres the equipped ring name, draws the panel and five ring icons, pulses the selected icon and decrements the visibility timer. |
| `0017A898` | effect_w28_e_draw_item_icon | 0 | inherited from the handover, not reviewed |
| `0017AA60` | Hud_DrawShadedTriangle | 3 | Emits a three-vertex GIF packet with a separate colour and position for each vertex. |
| `0017AB90` | Hud_DrawGrayRectangle | 3 | Converts position and dimensions to two screen vertices and sends a grey sprite at the requested alpha. |
| `0017ADC0` | Hud_DrawSolidRectangle | 3 | Unpacks an RGB colour, applies alpha and sends two corners of a flat GS sprite for the status panel selection row. |
| `0017B000` | Hud_DrawTexturedQuad | 3 | Emits a textured quad with four STQ, RGBAQ and XYZ vertices, repeating one supplied colour at every corner. |
| `0017B380` | Hud_DrawShadedTexturedQuad | 3 | Emits a textured quad using a distinct supplied colour at each corner in the same packet builder as Hud_DrawTexturedQuad. |
| `0017B708` | HudMessage_Add | 3 | Takes the first free line of hud_messages and fills it with the text and colour, 0xAA frames, no fade |
| `0017B788` | HudMessage_AddPrefixed | 2 | Like HudMessage_Add but formats the text behind the font control byte 1 and shows it 0x80 frames |
| `0017B810` | HudMessage_Update | 2 | Draws the first active hud_messages entry centred at y 0xC0 with its fade and colour, fades it in over 16 frames and out under 0x33 frames left, frees it when the timer runs out, then moves active entries to the front |
| `0017BBB8` | Hud_Reset | 2 | Closes the message window and ring select bar, clears every message line, the ring charge and the regeneration frame count; called from main |
| `0017BC40` | Hud_ClearOverlays | 2 | Closes the message window and ring select bar and clears every message line; the script reset command calls it |
| `0017BCB8` | MessageWindow_Update | 3 | Opens, closes and fades message_window, advances its entries by button or timer, steps the command kinds (text, wait, speed) and draws the frame and text each frame |
| `0017C0C8` | menu_spell_move_3d | 0 | inherited from the handover, not reviewed |
| `0017C1D0` | menu_spell_move_ground | 0 | inherited from the handover, not reviewed |
| `0017C2C0` | menu_spell_move_gravity | 0 | inherited from the handover, not reviewed |
| `0017C3D0` | menu_spell_noop_a | 0 | inherited from the handover, not reviewed |
| `0017C3D8` | Spell_SteerToTarget | 2 | the homing step of menu_spell_move_3d: while timer < max_timer turns the spell toward its target actor (mid-height) or, for team 2, the camera, at most PI / meta->turn_rate a frame; returns 1 when a team-1 spell has lost its target |
| `0017C500` | Spell_FindAimedActor | 2 | of the active actors (D_0034C320) within PI/8 pitch and PI/4 yaw of the camera view returns the nearest (distance less its radius, also written to out_dist); the casters take it as the target of a new spell |
| `0017C738` | Spell_CheckHits | 3 | Runs the selected hit test against actors and the player, checks guards, applies damage and returns the combined hit flags. |
| `0017CA10` | menu_spell_apply_actor_damage | 0 | inherited from the handover, not reviewed |
| `0017CB10` | menu_spell_apply_player_damage | 0 | inherited from the handover, not reviewed |
| `0017CBD0` | effect_w46_e_check_actor_hit_a | 0 | inherited from the handover, not reviewed |
| `0017CBF8` | effect_w46_e_check_actor_hit_b | 0 | inherited from the handover, not reviewed |
| `0017CC20` | menu_spell_return_zero | 0 | inherited from the handover, not reviewed |
| `0017CC28` | menu_spell_get_palette_color | 0 | inherited from the handover, not reviewed |
| `0017CC98` | effect_w46_e_scale_vectors_by_life | 0 | inherited from the handover, not reviewed |
| `0017CD10` | menu_spell_clear_extra | 0 | inherited from the handover, not reviewed |
| `0017CD20` | Spell_FindNearestOfTeam | 2 | returns the active spell nearest to pos (and its distance) among those whose team bits (flags 0x300) equal team, skipping self and the special spells; the seek spell takes it as its target |
| `0017CE38` | menu_spell_find_matching_slot | 0 | inherited from the handover, not reviewed |
| `0017CEC0` | menu_spell_bind_owner | 0 | inherited from the handover, not reviewed |
| `0017CF08` | menu_spell_noop_b | 0 | inherited from the handover, not reviewed |
| `0017CF10` | effect_w45_a_offset_pos_by_rot | 0 | inherited from the handover, not reviewed |
| `0017CFF8` | effect_w45_a_place_behind_camera | 0 | inherited from the handover, not reviewed |
| `0017D0B8` | Spell_AllocSlot | 3 | returns the first menu_spell_slots entry whose active id is 0 and its 1-based slot id, NULL when all 0x200 are in use |
| `0017D108` | effect_w33_c_spawn_camera_flash | 0 | inherited from the handover, not reviewed |
| `0017D290` | effect_w33_c_copy_camera_ground_pos | 0 | inherited from the handover, not reviewed |
| `0017D2D0` | effect_w33_c_find_spell_target | 0 | inherited from the handover, not reviewed |
| `0017D328` | effect_w46_e_bind_spell_target | 0 | inherited from the handover, not reviewed |
| `0017D398` | effect_w33_c_is_actor_hit | 0 | inherited from the handover, not reviewed |
| `0017D3B8` | effect_w33_c_mark_actor_hit | 0 | inherited from the handover, not reviewed |
| `0017D3E8` | effect_w33_c_is_player_hit | 0 | inherited from the handover, not reviewed |
| `0017D3F8` | effect_w33_c_mark_player_hit | 0 | inherited from the handover, not reviewed |
| `0017D408` | Spell_CheckInView | 2 | returns -1 when the camera-to-spell pitch is off by more than PI/8 or the yaw by more than PI/4, 0 otherwise; writes the camera distance; callers pick the nearest spell in view |
| `0017D598` | effect_w33_c_follow_target_center | 0 | inherited from the handover, not reviewed |
| `0017D608` | effect_w29_b_copy_target_pos | 0 | inherited from the handover, not reviewed |
| `0017D640` | effect_w29_b_copy_target_xz | 0 | inherited from the handover, not reviewed |
| `0017D670` | effect_w29_b_check_floor | 0 | inherited from the handover, not reviewed |
| `0017D6B8` | effect_w29_b_init_actor_target | 0 | inherited from the handover, not reviewed |
| `0017D6F0` | effect_w29_b_init_player_target | 0 | inherited from the handover, not reviewed |
| `0017D710` | effect_w29_b_max_actor_mark | 0 | inherited from the handover, not reviewed |
| `0017D730` | effect_w29_b_set_active_actor_marks | 0 | inherited from the handover, not reviewed |
| `0017D768` | effect_w29_b_max_actor_rank | 0 | inherited from the handover, not reviewed |
| `0017D788` | effect_w29_b_get_actor_resist | 0 | inherited from the handover, not reviewed |
| `0017D7A8` | effect_w29_b_get_target_bounds | 0 | inherited from the handover, not reviewed |
| `0017D7F0` | effect_w29_b_calc_launch_pitch | 0 | inherited from the handover, not reviewed |
| `0017D900` | effect_w29_b_set_spell_faction | 0 | inherited from the handover, not reviewed |
| `0017D930` | effect_w45_a_is_special_spell | 0 | inherited from the handover, not reviewed |
| `0017D968` | effect_w29_b_spawn_spell | 0 | inherited from the handover, not reviewed |
| `0017DA38` | effect_w29_b_dispatch_init | 0 | inherited from the handover, not reviewed |
| `0017DA70` | Spell_UpdateAll | 3 | Builds the active actor list used by Spell_CheckHits, dispatches each active spell by ID and deactivates slots when their timers expire. |
| `0017DB98` | effect_w29_b_spell_0_init | 0 | inherited from the handover, not reviewed |
| `0017DBE8` | effect_w29_b_spell_0_update | 0 | inherited from the handover, not reviewed |
| `0017DC30` | SpiralBoltSpell_Launch | 1 | state 0 of spell 0 (D_0034C0E0): spawns the cast effect 0xE at timer 0xA, then plays the launch sound and starts the flight |
| `0017DCC0` | SpiralBoltSpell_Fly | 1 | state 1 of spell 0: moves, tests hits (sound 0x1F5 and the burst state on a hit) and trails sprites whose roll turns with the frame counter |
| `0017E1C8` | SpiralBoltSpell_Burst | 1 | state 2 of spell 0: at timer 0x1E clears its faction and scatters 24 sparks and 4 puffs |
| `0017E578` | effect_w34_d_spell_b_init | 0 | inherited from the handover, not reviewed |
| `0017E5C8` | effect_w34_d_spell_b_update | 0 | inherited from the handover, not reviewed |
| `0017E610` | HoldBoltSpell_Launch | 1 | state 0 of spell 1 (D_0034C0F0): spawns the cast effect 0xE at timer 0xA, then plays the launch sound and starts the flight (BoundSpell_Launch with another timer) |
| `0017E6A8` | HoldBoltSpell_Fly | 2 | The bolt's movement state marks the target after a hit and switches to the hold state. |
| `0017ED40` | HoldBoltSpell_Hold | 1 | state 2 of spell 1, entered when the flight hits and marks the target: glows at the spell, starts a sound loop and sparks at timer 0x3C, ends it with floor splashes at timer 1 (as BoundSpell_Hold) |
| `0017F3C0` | effect_w34_e_ring_burst_emit | 0 | inherited from the handover, not reviewed |
| `0017F570` | effect_w34_e_spell_end | 0 | inherited from the handover, not reviewed |
| `0017F580` | SparkRingBurst_Update | 2 | The update table for spell kind 2 selects this one-frame effect, which emits two groups of rotating sparks followed by five ring sprites. |
| `0017FAC8` | effect_w45_a_reset_spell_ground | 0 | inherited from the handover, not reviewed |
| `0017FAF0` | TripleRingSpell_Update | 1 | update of spell 3 (D_0034BD68[3]), whose init leaves it one frame: spawns two ring sprites (0x17) and a flare (0x22) of three sizes at its position |
| `0017FCA8` | effect_w33_b_spell_5_init | 0 | inherited from the handover, not reviewed |
| `0017FCE8` | FanSpell_Update | 1 | update of spell 4 (D_0034BD68[4]): spawns the cast effect 0xD at timer 0x28, then from timer 24 down every eighth frame spawns a spell 5 at its position, its yaw stepped by a quarter pi each time and given its own parameters |
| `0017FE28` | effect_w33_b_spell_6_init | 0 | inherited from the handover, not reviewed |
| `0017FE48` | FanBolt_Update | 2 | FanSpell_Update emits kind 5 bolts and the kind 5 update moves each bolt, checks hits and spawns kind 6 at a struck actor. |
| `00180200` | effect_w33_b_spell_7_init | 0 | inherited from the handover, not reviewed |
| `00180228` | FanBoltStrike_Update | 2 | entry 6 of the spell update table D_0034BD68; the fan bolt (spell 5) starts spell 6 at the actor it strikes; flashes a ring while its timer runs, sparks at frame 100, smoke near its end, random motes |
| `001808A0` | effect_w35_f_burst_spell_init | 0 | inherited from the handover, not reviewed |
| `001808E8` | OrbStormSpell_Update | 2 | The kind 7 update charges and emits 32 kind 8 orbs when its timer reaches 64. |
| `00181210` | OrbBoltSpell_Init | 2 | entry 8 of the spell init table D_0034BB30 (kind 8, whose update is effect_emit_f_orb_a_update); binds the target and starts 32 back along its direction like BoltSpell_Init |
| `001812C8` | effect_emit_f_orb_a_update | 0 | inherited from the handover, not reviewed |
| `00181310` | effect_emit_f_orb_a_fly | 0 | inherited from the handover, not reviewed |
| `00181460` | effect_emit_f_orb_a_burst | 0 | inherited from the handover, not reviewed |
| `00181578` | OrbBoltSpell_Impact | 1 | state 2 of spell 8 (D_0034C100), which effect_emit_f_orb_a_fly enters on a hit: clears its faction, spawns a flash and six sparks round the point (as BoltSpell_Burst) |
| `001817F8` | BeamEffect_Init | 3 | The kind 9 initialisation slot clears the faction and copies both beam endpoints from the particle parameter block. |
| `00181838` | BeamEffect_Update | 3 | The kind 9 update turns towards the saved beam endpoint and spawns one of four particle variants between the two points. |
| `00181A58` | effect_emit_f_orb_c_init | 0 | inherited from the handover, not reviewed |
| `00181AA8` | effect_emit_f_orb_c_update | 0 | inherited from the handover, not reviewed |
| `00181AF0` | GreenOrbSpell_Launch | 2 | state 0 of the green orb (D_0034C110[0], before GreenOrbSpell_Fly and _Linger): spawns a ring of 16 sprites at the spell and moves it to state 1 with timer 0x79 |
| `00181CA8` | GreenOrbSpell_Fly | 1 | state 1 of spell 0xA (D_0034C110): moves, bobs its height with the frame counter and draws its orb sprite; on a hit or at timer 1 plays sounds 0x200 and 0x201 and enters GreenOrbSpell_Linger (state 2, timer 0x3D) |
| `00181EF8` | GreenOrbSpell_Linger | 1 | State 2 of spell kind 0xA (D_0034C110, init effect_emit_f_orb_c_init; state 0 spawns a ring of green particles): stays in place with a hit test every frame, at timer 60 bursts grey dust and 24 green sparks |
| `001822C0` | effect_emit_f_orb_d_init | 0 | inherited from the handover, not reviewed |
| `00182310` | effect_emit_f_orb_d_update | 0 | inherited from the handover, not reviewed |
| `00182358` | effect_emit_f_orb_d_setup | 0 | inherited from the handover, not reviewed |
| `001823F0` | FloatOrbSpell_Fly | 1 | State 1 of spell kind 0xB (D_0034C120, init effect_emit_f_orb_d_init): moves by the 3D move step bobbing on a sine of the frame counter with a palette-1 glow and two sparks; a hit or the end of its time plays sounds 0x200/0x201 and starts state 2 |
| `00182720` | FloatOrbSpell_SpinRings | 2 | Kind 0xB state 2 (FloatOrbSpell_Fly sets state 2, timer 0x12D): on its first frame (timer 0x12C) a burst of eight smoke puffs and 24 sparks; then five ring sprites turning about the orb at periods 60, 96, 128, 256 and 384 frames, 4 to 6 across and growing in over the first 30 frames, fading in over the first 120 and out over the last 60 (the timer counts down) |
| `00182ED8` | effect_emit_d_spell_a_init | 0 | inherited from the handover, not reviewed |
| `00182F00` | CastRing_Update | 1 | Update of spell kind 0xC, the cast effect BoltStormSpell_Update spawns with its palette in params.life (kept as max_timer by effect_emit_d_spell_a_init): at timer 5 a spinning ring in that palette and a grey glow, at timer 1 a smaller grey glow |
| `00183150` | effect_emit_d_spell_b_init | 0 | inherited from the handover, not reviewed |
| `00183170` | SmallCastRing_Update | 1 | Update of spell kind 0xD (spawned by func_0017FCE8): CastRing_Update with a shorter, smaller palette ring at timer 5 and a blue glow at timer 1 |
| `001833D0` | effect_emit_d_spell_c_init | 0 | inherited from the handover, not reviewed |
| `001833F0` | CastGlow_Update | 2 | Update of spell kind 0xE, which the charge states of the ring spells spawn (SpinSpell_Charge, MarkSpell_Charge, ...) with their palette in params.life (kept as max_timer by its init): glows in that palette every 4 frames, a grey puff at timer 0x14 |
| `001835E0` | ChargeOrbSpell_Init | 1 | Init of spell kind 0xF (D_0034BB30): fall speed 25, gravity 1 and a charge of 0.1 that ChargeOrbSpell_Update grows the orb by |
| `00183618` | ChargeOrbSpell_Update | 1 | Update of spell kind 0xF (D_0034BD68): while charging it sits between two bones of its caster scaled by the charge, at full charge it is thrown and falls, spawning kind 0x10 on impact |
| `00183930` | effect_emit_d_burst_init | 0 | inherited from the handover, not reviewed |
| `00183948` | ImpactBurst_Update | 2 | Update of spell kind 0x10, which Spell_FallAndSpawnImpact spawns where a falling spell lands (init effect_emit_d_burst_init, 60 frames): a looping sound, and at timer 0x3C a flash, a spark and up to eight beams cast outward along the floor |
| `00183D78` | effect_emit_d_beam_init | 0 | inherited from the handover, not reviewed |
| `00183D88` | effect_emit_d_beam_update | 0 | inherited from the handover, not reviewed |
| `00183E90` | effect_emit_d_arc_init | 0 | inherited from the handover, not reviewed |
| `00183EE0` | ArcBolt_Update | 1 | Update of spell kind 0x12 (init effect_emit_d_arc_init copies the spawn params over the record; spawned by effect_emit_d_beam_update): steps sub_timer segments a frame along its angles drawing one sprite each, and at random branches into a thinner kind 0x12 turned by ring_act_steer_target |
| `00184328` | effect_emit_d_delay_init | 0 | inherited from the handover, not reviewed |
| `00184338` | effect_w34_c_spawn_mist_trail | 0 | inherited from the handover, not reviewed |
| `00184588` | effect_w34_c_wave_spell_init | 0 | inherited from the handover, not reviewed |
| `001845B8` | DustRing_Update | 1 | Update of spell kind 0x14 (spawned by entity_w46_h_spawn_spell_params with count, life and speed; init effect_w34_c_wave_spell_init): spawns max_timer brown particles fanned round the spell at the floor height |
| `00184820` | effect_w34_c_cluster_spell_init | 0 | inherited from the handover, not reviewed |
| `00184830` | ClusterSpell_Update | 2 | Update of spell kind 0x15 (D_0034BD68), whose init is effect_w34_c_cluster_spell_init: hit test for five frames, then one of its bursts (D_0034C130) picked at random |
| `00184930` | ClusterSpell_BurstGlow | 1 | Entry of the kind 0x15 burst table: a palette-0 glow, a yellow flash and two randomly turned palette-4 sprites at the given point |
| `00184C18` | ClusterSpell_BurstPuffs | 1 | Entry of the kind 0x15 burst table: three to five grey puffs and sparks scattered round the given point |
| `00184E30` | effect_w34_c_cluster_burst_noop | 0 | inherited from the handover, not reviewed |
| `00184E38` | effect_w45_a_drop_spell_a | 0 | inherited from the handover, not reviewed |
| `00184E68` | RadialShockwave_Update | 2 | Update of spell kind 0x16, sibling of ShockwaveRing_Update (0x17) and ForwardShockwave_Update (0x19): flat rings at timers 0, 12 and 24, four ring puffs 150-400 out at timers 0-3, two ring flashes and a wave (0x23) at timer 40, and from timer 36 six flares (0x22) and six rising smoke trails (0xC) a frame thrown in all directions |
| `001856C0` | effect_w45_a_drop_spell_b | 0 | inherited from the handover, not reviewed |
| `001856F0` | ShockwaveRing_Update | 2 | Update of spell kind 0x17 (entity_spawn_effect_simple(0x17, ...) spawns it): flat ring sprites (0x17, pitch 90 degrees) sized by SpellWorkScale.scale at timer 0, 12 and 24 and two flashes at 40; two ring puffs 50-200 out at timers 10-13; from timer 39 a ring of eight sparks (2) thrown outward each frame |
| `00185D60` | effect_w35_c_beam_init | 0 | inherited from the handover, not reviewed |
| `00185DB0` | BurstOrbSpell_Update | 2 | Update of spell kind 0x18 (D_0034BD68): moves by the state table, glows for 400 frames (fading in over the first 60 and out over the last 60), every 32 frames sets off burst_orb_spell_bursts[0] at a random point 32-96 ahead of it and, 16 frames later, at itself |
| `00186258` | BurstOrbSpell_Burst | 1 | burst_orb_spell_bursts[0], set off by BurstOrbSpell_Update: sound 0x202 at the orb, a flash, two spinning flares, a spark and two smoke puffs at the given point |
| `001866B8` | effect_w35_c_beam_noop_a | 0 | inherited from the handover, not reviewed |
| `001866C0` | effect_w35_c_beam_noop_b | 0 | inherited from the handover, not reviewed |
| `001866C8` | effect_w45_a_drop_spell_c | 0 | inherited from the handover, not reviewed |
| `001866F8` | ForwardShockwave_Update | 2 | Update of spell kind 0x19, the larger sibling of ShockwaveRing_Update (kind 0x17): four ring puffs 250-550 out at timers 0-3, two flat ring flashes and a wave (0x24) along its yaw at timer 40, and from timer 36 six flares (0x22) a frame thrown backward along its yaw within PI/8 either side |
| `00186D70` | ArcBurstSpell_Init | 2 | Init of spell kind 0x1A (D_0034BB30), whose strike state is ArcBurstSpell_Strike; same body as WaveSpell_Init |
| `00186DD8` | effect_w33_e_update | 0 | inherited from the handover, not reviewed |
| `00186E10` | effect_w33_e_state_0 | 0 | inherited from the handover, not reviewed |
| `00186E28` | ArcBurstSpell_Fly | 1 | Kind 0x1A state 1 (D_0034C150[1]): moves by the state table with two points orbiting it joined by beams (Spell_OrbitPointPair, Spell_EmitBeam); on contact it expires (wrong faction, lost target or wall hit 0x100), sets timer 1 when ring_cast_f_probe_max_height finds room, else enters state 2 with timer 0xD3 and marks the target |
| `00187150` | ArcBurstSpell_Gather | 2 | The spell's orbiting glows converge on the target as it emits three arcs before entering the strike state. |
| `00187640` | ArcBurstSpell_Strike | 2 | kind 0x1A state 3 (D_0034C150[3]); same body as WaveSpell_Strike (target damage at timer 0x3C, flashes, spark burst at 0x2D, sparks pulled in from a sphere) with palettes 4/8 |
| `00187BD8` | ArcBurstSpell_Burst | 2 | ArcBurstSpell_Fly enters this state on expiry or impact to test hits, play the burst sound and emit sparks and rings. |
| `00187F78` | SpinSpell_Init | 2 | kind 0x1B init (D_0034BB30): places the spell 96 ahead, binds its target and starts state 0 with a 10-frame timer, as the other spell inits; the kind of SpinSpell_Charge/Fly |
| `00187FD8` | effect_w31_g_spell_a_update | 0 | inherited from the handover, not reviewed |
| `00188020` | SpinSpell_Charge | 2 | kind 0x1B state 0 (D_0034C168): at timer 10 spawns the cast effect, below 2 plays the launch sound and enters state 1 for 45 frames, as the other spell charges |
| `001880B8` | SpinSpell_Fly | 1 | kind 0x1B state 1: moves the spell, emits a dual burst on a hit and spawns a sprite each frame whose model yaw turns with the timer (a spinning spell) |
| `001882B8` | effect_w38_i_spell_init | 0 | inherited from the handover, not reviewed |
| `00188308` | effect_w31_g_spell_b_update | 0 | inherited from the handover, not reviewed |
| `00188350` | MarkSpell_Charge | 1 | kind 0x1C state 0 (D_0034C170): the shared spell charge shape, starting a looping flight sound; its fly state marks the actor it hits (effect_w29_b_max_actor_mark) |
| `001883E8` | MarkSpell_Fly | 2 | The state between MarkSpell_Charge and MarkSpell_Hold moves the spell, checks hits and marks the struck actor for 120 frames. |
| `00188AA8` | MarkSpell_Hold | 1 | kind 0x1C state 2 (D_0034C170[2]), entered from state 1 on a hit (timer 0x78, effect_w29_b_max_actor_mark): looping se 0x1F6 and effect_w29_b_set_spell_faction at timer 0x60, sparkle sprites, at timer 1 stops the loop and bursts six sparks |
| `00189198` | effect_w34_a_spell_init | 0 | inherited from the handover, not reviewed |
| `001891C8` | effect_w34_a_spell_update | 0 | inherited from the handover, not reviewed |
| `00189360` | effect_w34_a_spell_noop | 0 | inherited from the handover, not reviewed |
| `001893E0` | LobSpell_Impact | 2 | The lob spell enters this state on a floor hit, emitting twelve radial particles and sixteen more positioned from floor checks. |
| `00189810` | LobSpell_AimArc | 2 | solves the projectile launch angle asin(g*d/v^2)/2 (capped at 45 degrees) for the distance to effect_camera_spawn_pos and splits the speed into forward and vertical parts; called by kind 0x1D state 0 at launch |
| `001898F0` | effect_w49_g_pillar_init | 0 | inherited from the handover, not reviewed |
| `00189948` | effect_w36_c_spell_update | 0 | inherited from the handover, not reviewed |
| `00189990` | HoverOrbSpell_Charge | 1 | kind 0x1E state 0 (D_0034C190): the shared charge shape with a 361-frame timer for the hovering orb state that follows |
| `00189A00` | HoverOrbSpell_Hover | 1 | kind 0x1E state 1 (D_0034C190[1]): bobs pos[1] on a sine of the frame counter, turns two angles (0x48/0x4C) and draws a glow (0x22) and three ring sprites (0x1F); a hit (Spell_CheckHits) starts state 2 (HoverOrbSpell_Land) with timer 0x3D |
| `0018A3B0` | HoverOrbSpell_Land | 1 | kind 0x1E state 2: at timer 45 snaps the spell to the floor with a sound, then hits round it while the timer is 31 or more and runs three emitters |
| `0018A468` | effect_emit_e_orb_cleanup_a | 0 | inherited from the handover, not reviewed |
| `0018A470` | effect_emit_e_orb_noop_a | 0 | inherited from the handover, not reviewed |
| `0018A478` | effect_emit_e_orb_cleanup_b | 0 | inherited from the handover, not reviewed |
| `0018A480` | effect_emit_e_orb_noop_b | 0 | inherited from the handover, not reviewed |
| `0018A488` | effect_w40_j_spell_init | 0 | inherited from the handover, not reviewed |
| `0018A4D8` | BlastBoltSpell_Update | 1 | kind 0x21 update (D_0034BD68): flies with a looping sound and trail sprites and on a hit spawns a kind 0x22 spell (the blast) with its parameters |
| `0018A8B0` | BlastBoltSpell_PickTrailPoint | 2 | picks a random angle round the reverse of the spell rot, wraps it, and returns that rot and the point 32 units along it from the spell; BlastBoltSpell_Update spawns a trail sprite there |
| `0018AAB8` | effect_emit_e_blast_init | 0 | inherited from the handover, not reviewed |
| `0018AAE0` | BlastSpell_Update | 2 | kind 0x22 update (D_0034BD68), the blast BlastBoltSpell_Update spawns on a hit: each frame two blast sprites (0xA) round the reversed spell yaw and two sparks (0xE) |
| `0018AFD8` | effect_emit_e_beam_init | 0 | inherited from the handover, not reviewed |
| `0018B198` | effect_emit_e_target_orb_init | 0 | inherited from the handover, not reviewed |
| `0018B1B0` | effect_emit_e_target_orb_update | 0 | inherited from the handover, not reviewed |
| `0018B3E8` | TargetOrbSpell_Burst | 1 | kind 0x24 state 1 (D_0034C1A0[1]): follows the target, ends on Spell_CheckHits == 0x100, otherwise plays se 0x1FD and bursts a cross of ring sprites (0x17), a flash (0x22) and 32 sparks (2) |
| `0018B8A8` | effect_w36_a_trail_init | 0 | inherited from the handover, not reviewed |
| `0018B8E8` | TrailEmitter_Update | 1 | kind 0x25 update (D_0034BD68): in the first sub_timer frames of every max_timer frames (set by its init from the spawn parameters) spawns a flickering sprite at a random offset across the spell heading, spread over its work scale |
| `0018BB80` | effect_w36_a_burst_init | 0 | inherited from the handover, not reviewed |
| `0018BBA0` | BurstEmitter_Update | 1 | kind 0x26 update (D_0034BD68): spawns four sprites of kind 0x20 at random pitch and size from the spell, then one of kind 0x1A on the floor height its legacy init stored in state |
| `0018BE70` | effect_w32_b_pillar_init | 0 | inherited from the handover, not reviewed |
| `0018BE88` | effect_w32_b_pillar_update | 0 | inherited from the handover, not reviewed |
| `0018BEC0` | GlowPillarSpell_FadeIn | 1 | kind 0x27 state 0 (D_0034C1A8, the legacy pillar kind): draws the pillar sprite with its brightness rising over the 240 frames of the timer, then starts state 1 with a 520-frame timer and zero scale |
| `0018C030` | effect_w32_b_pillar_active | 0 | inherited from the handover, not reviewed |
| `0018C390` | effect_w35_g_flare_end | 0 | inherited from the handover, not reviewed |
| `0018C3A0` | effect_w35_g_camera_flash_init | 0 | inherited from the handover, not reviewed |
| `0018C540` | effect_w35_g_flash_end | 0 | inherited from the handover, not reviewed |
| `0018C550` | RadialBurstSpell_Update | 1 | kind 0x29 update (D_0034BD68): turns the spell to six angles round a 160-unit circle and spawns 16 particles of kind 2 at each, with random fade and spread |
| `0018C730` | effect_w31_h_spark_emitter_init | 0 | inherited from the handover, not reviewed |
| `0018C780` | SparkEmitter_Update | 2 | Update of spell kind 0x2A (init effect_w31_h_spark_emitter_init copies the spawn parameters into the spell): every interval frames spawns one particle of kind 0x27 with a random tilt and spin. |
| `0018C938` | effect_w31_h_beam_emitter_init | 0 | inherited from the handover, not reviewed |
| `0018C9E8` | effect_w31_h_beam_emitter_update | 0 | inherited from the handover, not reviewed |
| `0018CA10` | effect_w31_h_clear_active_flag | 0 | inherited from the handover, not reviewed |
| `0018CA18` | effect_w31_h_noop | 0 | inherited from the handover, not reviewed |
| `0018CA20` | SpiralSpell_Init | 3 | The initialiser for the timed spiral places the spell at the floor below its probe and starts its 400-frame duration. |
| `0018CAD0` | SpiralSpell_Update | 3 | The spell update table pairs this routine with SpiralSpell_Init. It moves along the ground during the opening phase, tests hits and emits a pair of rising spirals every fourth frame. |
| `0018D168` | effect_w32_c_bolt_spell_init | 0 | inherited from the handover, not reviewed |
| `0018D1D8` | effect_w32_c_bolt_spell_update | 0 | inherited from the handover, not reviewed |
| `0018D2B0` | effect_w32_c_lightning_clear | 0 | inherited from the handover, not reviewed |
| `0018D2C8` | effect_w32_c_lightning_update | 0 | inherited from the handover, not reviewed |
| `0018D300` | LightningSpell_Aim | 1 | State 0 of spell kind 0x2F (D_0034C1B8): takes the nearest target (func_0017C500), places the strike point, spawns the bolt particle (kind 0x32) and enters state 1 when the target is within 1024. |
| `0018D500` | LightningSpell_Strike | 2 | kind 0x2F state 1 (D_0034C1B8[1]); plays the strike se, spawns the bolt cross, the flash and 32 sparks |
| `0018D9C8` | effect_w35_a_spell_init | 0 | inherited from the handover, not reviewed |
| `0018DA18` | GroundBurstSpell_Update | 2 | The update table for kind 0x30 selects this ground-tracking spell, which tests hits and emits periodic bursts in groups of four and eight. |
| `0018E180` | effect_emit_b_ring_init | 0 | inherited from the handover, not reviewed |
| `0018E1C8` | effect_emit_b_ring_update | 0 | inherited from the handover, not reviewed |
| `0018E200` | TrapSpell_Charge | 1 | State 0 of spell kind 0x34 (D_0034C1C0): spawns the cast effect 0xE at timer 10, then plays SE 0x1F4 and enters state 1, which waits up to 0x4B0 frames for a hit or the ground. |
| `0018E290` | TrapSpell_AwaitTrigger | 2 | Trap spell state 1: glows until an actor touches it (Spell_CheckHits hit 1/0x100/0x200), then state 2 and marks the target; ends on a ground hit. |
| `0018E7B0` | TrapSpell_Spring | 2 | Trap spell state 2, set by TrapSpell_AwaitTrigger when an actor touches the trap: its sparks and burst; at timer 1 stops the loop sound and plays SE 0x1F8. |
| `0018EDF0` | effect_emit_b_trail_init | 0 | inherited from the handover, not reviewed |
| `0018EE38` | effect_emit_b_trail_update | 0 | inherited from the handover, not reviewed |
| `0018EE70` | GroundTrailSpell_Charge | 2 | State 0 of spell kind 0x35 (D_0034C1D0): spawns the cast effect 0xE at timer 10, then starts the loop SE 0x218 and enters state 1, which runs the ground move step. |
| `0018EF08` | GroundTrailSpell_Move | 2 | The ground movement state checks hits and emits two trail particles with different palettes every five frames. |
| `0018F170` | effect_emit_b_orb_init | 0 | inherited from the handover, not reviewed |
| `0018F1C8` | effect_emit_b_orb_update | 0 | inherited from the handover, not reviewed |
| `0018F200` | LatchSpell_Charge | 1 | State 0 of spell kind 0x36 (D_0034C1D8): spawns the cast effect 0xE at timer 10, then plays SE 0x1FB and enters state 1 (fly); state 2 follows the struck target (effect_w33_c_follow_target_center). |
| `0018F298` | LatchSpell_Fly | 2 | Latch spell state 1 (between LatchSpell_Charge and LatchSpell_Cling): runs the move step, bobs the spell and draws two turning sprites; a hit (Spell_CheckHits) starts state 2 with timer 0x12D, marks the target and plays SE 0x209. |
| `0018F6D0` | LatchSpell_Cling | 1 | State 2 of spell kind 0x36 (D_0034C1D8): eases onto the struck target centre, then follows it (effect_w33_c_follow_target_center) spawning two spinning particles each frame. |
| `0018FC10` | effect_emit_b_ground_init | 0 | inherited from the handover, not reviewed |
| `0018FC78` | CameraFieldSpell_Update | 2 | The state table for kind 0x37 selects this camera-centred effect, which follows the eye position, checks hits and emits particles on a timer. |
| `001901A0` | player_w50_h_burst_spell_init | 0 | inherited from the handover, not reviewed |
| `001901F0` | player_w30_g_spell_update | 0 | inherited from the handover, not reviewed |
| `00190238` | WhirlSpell_Charge | 1 | State 0 of spell kind 0x38 (D_0034C1E8): spawns the cast effect 0xE at timer 10, then plays SE 0x1FB and enters state 1 (fly); state 2 spins the spell where it struck. |
| `001902C8` | WhirlSpell_Fly | 1 | State 1 of spell kind 0x38 (D_0034C1E8): runs the move step and spawns its trail; on a Spell_CheckHits hit plays SE 0x1F5 and enters state 2. |
| `001904F8` | WhirlSpell_TurnBack | 1 | kind 0x38 state 2 (D_0034C1E8[2]): turns the spell round (yaw + PI, pitch negated) and spawns particle kind 0x5E at the floor |
| `00190688` | player_w34_b_spell_init | 0 | inherited from the handover, not reviewed |
| `001906D8` | player_w34_b_spell_update | 0 | inherited from the handover, not reviewed |
| `00190720` | GroundRushSpell_Charge | 1 | State 0 of spell kind 0x39 (D_0034C1F8): spawns the cast effect 0xE at timer 10, then starts the loop SE 0x1F7 and enters state 1, which runs the ground move step. |
| `001907B8` | GroundRushSpell_Run | 2 | kind 0x39 state 1 (D_0034C1F8[1]): moves along the ground (move_ground), on a hit sets state 2, spawns the rushing dust and sparks |
| `00190D78` | GroundRushSpell_Burst | 2 | Ground rush spell state 2 (after GroundRushSpell_Run): stops the loop sound, plays SE 0x1FF and spawns its puffs, sparks and flakes. |
| `00191440` | map_zone_a_heal_init_a | 0 | inherited from the handover, not reviewed |
| `001914A8` | MinorHealSpell_Update | 2 | Update of spell kind 0x3A (D_0034BD68): camera flash while the timer runs down, adds func_001BBC00(stats, elem_power) * 16 / 10 HP at 0x30 (HealSpell_Update adds * 32 / 10). |
| `00191640` | MinorHealSpell_SpawnSprites | 2 | Called by the kind 0x3A init (map_zone_a_heal_init_a): spawns 16 screen sprites (kind 0x35) at random points, as HealSpell_SpawnSprites does for the larger heal. |
| `001918B8` | player_w40_a_spell_init | 0 | inherited from the handover, not reviewed |
| `00191908` | map_zone_a_orb_update | 0 | inherited from the handover, not reviewed |
| `00191950` | HealOrbSpell_Charge | 2 | State 0 of the heal orb spell (D_0034C208 before HealOrbSpell_Sparkle): spawns the cast effect 0xE at timer 10 and enters state 1 with timer 0x8D. |
| `001919E8` | HealOrbSpell_Fly | 2 | State 1 of the heal orb spell: runs the move state, and on a Spell_CheckHits hit plays SE 0x200/0x201 and enters the sparkle state 2. |
| `00191AF8` | HealOrbSpell_Sparkle | 1 | state 2 of spell kind 0x3A (D_0034C208[2], dispatched by map_zone_a_orb_update): plays sound 0x207 when Spell_CheckHits reports a hit, and every 4 frames spawns a kind 0x0C particle near the spell in a random palette colour (D_0034BFB0) |
| `00191DC8` | map_zone_a_cure_init | 0 | inherited from the handover, not reviewed |
| `00191E10` | CureSpell_Update | 2 | update of spell kind 0x3D (D_0034BD68) whose init is map_zone_a_cure_init: spawns its two bursts at frames 110 and 80, plays its sounds, runs the flash and clears game_work_state.unk_272[0] (a status gate) at frame 60 |
| `00191F10` | CureSpell_SpawnGlow | 1 | called once by CureSpell_Update at frame 110: spawns one screen sprite (particle kind 0x69/0x35, GS TEX0 in the spawn parameters) at the screen centre in palette colour 4 |
| `00192088` | CureSpell_SpawnRings | 1 | called once by CureSpell_Update at frame 80: spawns three screen sprites (kind 0x2A/0x35) at the screen centre, growing to scale 4, 8 and 10, in palette colour 3 |
| `001922C0` | CureSpell_Flash | 2 | called by CureSpell_Update below frame 80: a camera flash of colour (0, 24, 16) that rises over 16 frames and falls over 64 |
| `001923D0` | map_zone_a_heal_init_b | 0 | inherited from the handover, not reviewed |
| `00192438` | HealSpell_Update | 2 | update of spell kind 0x3E (init map_zone_a_heal_init_b): camera flash rising then falling, and at frame 60 player_add_hp with the element power of the spell (func_001BBC00) times 3.2 |
| `001925D8` | HealSpell_SpawnSprites | 1 | called once by map_zone_a_heal_init_b (init of spell kind 0x3E): spawns 8 then 32 screen sprites (kinds 0x69 and 0x59, GS TEX0 in the spawn parameters) at random points on screen, in palette colour 4 |
| `001929F0` | InvisibleSpell_Init | 3 | The Invisible ring selects spell 0x3F, whose initialiser sets its timer to 480 frames or 420 on a repeat cast. |
| `00192AB0` | InvisibleSpell_Update | 3 | The update entry for Invisible fades a camera flash according to the timer and spawns a screen sprite every 32 frames. |
| `00192BB0` | InvisibleSpell_SpawnSprite | 3 | InvisibleSpell_Update calls this every 32 frames to spawn a screen sprite using palette colour four. |
| `00192D30` | player_w31_e_homing_spell_init | 0 | inherited from the handover, not reviewed |
| `00192E18` | player_spell_track_update | 0 | inherited from the handover, not reviewed |
| `00192EE8` | player_spell_rotate_dir_a | 0 | inherited from the handover, not reviewed |
| `00192F88` | player_w48_g_reflect_target_spell | 0 | inherited from the handover, not reviewed |
| `00193020` | TrackSpell_FindNearestSpell | 2 | returns the nearest active, enabled spell of the given team (smallest func_0017D408 value) other than itself; player_spell_track_update stores it as its target spell |
| `00193148` | player_spell_orb_init | 0 | inherited from the handover, not reviewed |
| `00193230` | player_spell_orb_update | 0 | inherited from the handover, not reviewed |
| `00193300` | OrbSpell_EmitBeam | 2 | Same body as WaveSpell_EmitBeam: a beam particle (kinds 0xB/0x2B) from one point toward another when they are 50 or more apart; the orb spell ring (OrbSpell_SpawnRing) calls it. |
| `00193440` | player_spell_rotate_dir_b | 0 | inherited from the handover, not reviewed |
| `001934E0` | OrbSpell_FindNearestSpell | 2 | returns the nearest active, enabled spell of the given team (smallest func_0017D408 value) other than itself; player_spell_orb_init/update store it as the target spell |
| `00193608` | player_spell_burst_init | 0 | inherited from the handover, not reviewed |
| `00193658` | BurstSpell_Update | 2 | update of spell kind 0x42 (D_0034BD68[0x42]): camera flash in palette colour 5 rising over frames 16-32 and falling over 0-16, plus a kind 0x22 particle scaled by the same alpha |
| `00193828` | BurstSpell_SpawnSprites | 1 | called once by player_spell_burst_init (init of spell kind 0x42): spawns 16 screen sprites (kind 0x69/0x35, GS TEX0 in the spawn parameters) at random screen positions, random scale 0.25-2, in palette colour 5 |
| `00193AA0` | player_spell_storm_init | 0 | inherited from the handover, not reviewed |
| `00193B30` | player_spell_storm_update | 0 | inherited from the handover, not reviewed |
| `00193B68` | StormSpell_Charge | 2 | state 0 of the storm spell (D_0034C218[0], dispatched by player_spell_storm_update): grows the ring wave over 0xB4 frames, starts the looping sound, then switches to state 1 |
| `00193C10` | StormSpell_Strike | 2 | Storm spell state 1 (StormSpell_Charge sets state 1, timer 0x141): every 15 frames a bolt (0x77) at a random point 50-300 from the spell with SE 0x211, burst, splash and a hit test; at timer 1 state 2 (StormSpell_FadeOut). |
| `00193F68` | StormSpell_FadeOut | 2 | state 2 of the storm spell (D_0034C218[2]): stops the looping sound at frame 40, shrinks the ring effect and fades the camera flash |
| `001940F8` | player_spell_fade_color_a | 0 | inherited from the handover, not reviewed |
| `001941C8` | BarrierSpell_Init | 3 | init of spell kind 0x45: prints "barrier redo!!" when it replaces a running copy, sets the player aura timer to 600 frames |
| `001942C8` | BarrierSpell_Update | 2 | update of spell kind 0x45 (D_0034BD68), whose init is BarrierSpell_Init: keeps the spell at the camera and draws the aura particle, faded in and out over the aura timer |
| `00194440` | player_w38_f_target_spell_init | 0 | inherited from the handover, not reviewed |
| `001944E8` | player_spell_barrage_update | 0 | inherited from the handover, not reviewed |
| `00194520` | TargetSpell_SpawnBolts | 1 | state 0 of spell kind 0x46 (D_0034C228[0]): snaps to the target (timer 1 when lost), aura rising over 90 frames and fading after 330, and every 10 frames from 91 to 330 spawns a kind 0x47 spell at a random point 1500-2250 units round it |
| `00194858` | player_spell_fade_color_b | 0 | inherited from the handover, not reviewed |
| `00194928` | player_w49_h_spell_a_init | 0 | inherited from the handover, not reviewed |
| `00194978` | player_spell_homing_update | 0 | inherited from the handover, not reviewed |
| `001949B0` | player_w37_f_burst_update | 0 | inherited from the handover, not reviewed |
| `00194B38` | TargetBoltSpell_Fly | 1 | state 1 of spell kind 0x47 (D_0034C230[1]), the bolts TargetSpell_SpawnBolts spawns: runs effect_spell_state_funcs[0] and Spell_CheckHits; on a hit (1, 0x200) two hit effects and sound 5, on 0x100 func_001A12C0 and timer 1, else a trail particle (kind 0x74) or the scatter spark at its last frame |
| `00194D08` | player_w37_f_calc_target_dir | 0 | inherited from the handover, not reviewed |
| `00194D38` | SkySpell_Init | 2 | init of spell kind 0x48 (D_0034BB30[0x48]): gives up (state 4, 64 frames) with no target within 2048 or no ground point, else keeps the target, pitches down, keeps its start height in origin_y, 60 frames of state 0 and marks the target (0x118) |
| `00194DF8` | map_spell_sky_update | 0 | inherited from the handover, not reviewed |
| `00194E40` | player_w37_i_sky_charge | 0 | inherited from the handover, not reviewed |
| `00194F58` | SkySpell_Fall | 2 | state 1 of the sky spell (D_0034C238[1]): moves with effect_spell_state_funcs[0], trail particle and column (func_001A2528); when below the ground point it spawns ripple and shockwave rings, plays 0x20D, keeps its target in struck_target and goes to state 2 for 90 frames |
| `00195138` | SkySpell_Strike | 2 | state 2 of the sky spell (D_0034C238[2]): beam hits between its position and 550 below at frames 60 and 30, column shrinking with the timer; at frame 1 stops its loop sound and goes to state 3 |
| `00195318` | SkySpell_Dissipate | 2 | state 3 of the sky spell (D_0034C238[3]): the column fades with timer/92 while every 4 frames two ring particles (kinds 0x2A, 0x29) rise from 600 below to the spell |
| `001955D0` | map_spell_sky_fade | 0 | inherited from the handover, not reviewed |
| `001956A0` | player_w49_h_spell_c_init | 0 | inherited from the handover, not reviewed |
| `00195760` | map_spell_pillar_update | 0 | inherited from the handover, not reviewed |
| `00195798` | PillarSpell_Rise | 2 | state 0 of the pillar spell (D_0034C250[0]): sound at 180, func_001A3490 and aura pulses while the timer runs down from 180, then func_001A3608, hides and syncs the target and goes to state 1 |
| `001959D8` | PillarSpell_Swirl | 2 | state 1 of the pillar spell (D_0034C250[1], dispatched by map_spell_pillar_update): pillar burst at its start, swirl particles widening over 65 frames, sound at frame 60, then state 2 |
| `00195AD8` | PillarSpell_Burst | 2 | state 2 of the pillar spell (D_0034C250[2]): PillarSpell_SpawnBeam pairs every 4 frames, func_001A2820 and two sounds at frame 4, then state 3 |
| `00195BE0` | PillarSpell_Strike | 2 | state 3 of the pillar spell (D_0034C250[3]): syncs the target above 64, camera flash and aura pulses fading, hit check (Spell_CheckHits) with sound 0x1F5 at frame 64 |
| `00195DA8` | map_spell_pillar_fade | 0 | inherited from the handover, not reviewed |
| `00195E78` | map_spell_pillar_hide_target | 0 | inherited from the handover, not reviewed |
| `00195E88` | map_spell_pillar_sync_target | 0 | inherited from the handover, not reviewed |
| `00195EB0` | player_w49_h_spell_e_init | 0 | inherited from the handover, not reviewed |
| `00195F70` | map_spell_drop_update | 0 | inherited from the handover, not reviewed |
| `00195FA8` | map_spell_drop_emerge | 0 | inherited from the handover, not reviewed |
| `001960A8` | DropSpell_Lift | 2 | state 1 of the drop spell (D_0034C268[1]): loop sound from 316 to 16, lifts the target on a sine curve (map_spell_drop_offset_target) with a glow, camera flash under 32, func_001A3A40/func_001A37C0 under 16, hit check at 16, then state 2 |
| `001962F8` | map_spell_drop_flash | 0 | inherited from the handover, not reviewed |
| `00196388` | map_spell_drop_fade | 0 | inherited from the handover, not reviewed |
| `00196458` | map_spell_drop_hide_target | 0 | inherited from the handover, not reviewed |
| `00196468` | map_spell_drop_offset_target | 0 | inherited from the handover, not reviewed |
| `00196498` | player_w49_h_spell_g_init | 0 | inherited from the handover, not reviewed |
| `00196538` | map_spell_vortex_update | 0 | inherited from the handover, not reviewed |
| `00196570` | map_spell_vortex_charge | 0 | inherited from the handover, not reviewed |
| `00196690` | VortexSpell_Grow | 1 | State 1 of the kind updated by map_spell_vortex_update (state table D_0034C278): in its last 20 frames draws the ring (func_001A4A68) and grows its second size by 2.5 a frame. |
| `00196818` | VortexSpell_Strike | 1 | State 2 of the same kind: draws the ring, at timer 145 spawns rings with a sound and tests the spell for hits (Spell_CheckHits), then flashes the screen. |
| `001969F8` | VortexSpell_Shrink | 1 | state 2 of the vortex spell (state table D_0034C278): its ring sizes shrink each frame (unk_3C -= 32, unk_40 *= 0.95) while the orb fades |
| `00196C00` | map_spell_vortex_fade | 0 | inherited from the handover, not reviewed |
| `00196CD0` | ring_spell_snare_hide_target | 0 | inherited from the handover, not reviewed |
| `00196CE0` | ring_spell_snare_release_target | 0 | inherited from the handover, not reviewed |
| `00196D08` | ring_spell_snare_init | 0 | inherited from the handover, not reviewed |
| `00196E08` | ring_spell_snare_update | 0 | inherited from the handover, not reviewed |
| `00196E40` | ring_spell_snare_charge | 0 | inherited from the handover, not reviewed |
| `00196F40` | ring_spell_snare_lock | 0 | inherited from the handover, not reviewed |
| `00197028` | SnareSpell_Strike | 1 | State 2 of the kind whose states are ring_spell_snare_charge/lock (state table D_0034C290): at timer 180 and 105 spawns the strike effects with sounds, flashes the screen and at 105 tests the spell for hits (Spell_CheckHits). |
| `00197288` | ring_spell_snare_fade | 0 | inherited from the handover, not reviewed |
| `00197358` | ring_spell_snare_hide_actor | 0 | inherited from the handover, not reviewed |
| `00197368` | ring_spell_snare_show_actor | 0 | inherited from the handover, not reviewed |
| `00197390` | player_w38_b_heal_init | 0 | inherited from the handover, not reviewed |
| `001973F8` | HealWaveSpell_Update | 2 | Update of the spell kind initialised by player_w38_b_heal_init (tables D_0034BB30/D_0034BD68): flashes the screen and at timer 60 adds HP computed by func_001BBC00 from the player's stats and the spell's element power. |
| `00197590` | HealWaveSpell_SpawnSprites | 1 | Called by player_w38_b_heal_init: spawns 32 screen sprites (particle kind 0x35) in random places along the bottom of the screen in palette colour 4. |
| `001977E8` | ring_spell_cure_init | 0 | inherited from the handover, not reviewed |
| `00197B28` | CureWaveSpell_SpawnCastSprites | 1 | screen sprite bursts (kind 0x35, two loops of 8 and 32) spawned once by ring_spell_cure_init when the cure spell is cast |
| `00197F40` | CureWaveSpell_SpawnSprites | 1 | spawns kind-0x35 screen sprites at random screen points; called only by the cure wave update while its timer is 0x59-0x68 |
| `00198158` | ProtectSpell_Init | 3 | The Protect ring selects spell 0x4F, whose initialiser sets its timer to 1800 frames or 1740 on a repeat cast. |
| `00198218` | ProtectSpell_Update | 3 | The update entry for Protect fades the camera flash and keeps the spell active until its timer runs out. |
| `00198368` | ProtectSpell_SpawnSprite | 3 | ProtectSpell_Update calls this on the offset 32-frame cycle to spawn a screen sprite with palette colour one. |
| `001984E8` | MissileSpell_Init | 1 | Init of the spell kind whose update is ring_spell_missile_update: offsets the spell 96 ahead of its caster and binds it to its target, then its states fly it at the target (func_00198618). |
| `00198538` | ring_spell_missile_update | 0 | inherited from the handover, not reviewed |
| `00198580` | MissileSpell_Launch | 1 | State 0 of the spell kind whose update is ring_spell_missile_update (state table D_0034C2A0): at timer 10 spawns spell 0xE at the spell, then plays a sound and enters the flight state. |
| `00198618` | MissileSpell_Fly | 1 | State 1 of the same kind: moves the spell with the shared flight handler, tests it for hits (Spell_CheckHits) and on a hit plays two sounds and ends; otherwise draws its trail. |
| `00198728` | player_w48_h_burst_trail_update | 0 | inherited from the handover, not reviewed |
| `001989A8` | ring_spell_beam_init | 0 | inherited from the handover, not reviewed |
| `00198A70` | ring_spell_beam_update | 0 | inherited from the handover, not reviewed |
| `00198AA8` | player_w48_h_beam_charge_update | 0 | inherited from the handover, not reviewed |
| `00198BB0` | ring_spell_beam_sustain | 0 | inherited from the handover, not reviewed |
| `00198C98` | BeamSpell_Fade | 1 | State 2 of the kind whose states are player_w48_h_beam_charge_update and ring_spell_beam_sustain (state table D_0034C2B0): the beam glow fades with the timer over 60 frames, with a screen flash, and at timer 60 the spell releases its marks. |
| `00198EA8` | player_w35_h_spell_init | 0 | inherited from the handover, not reviewed |
| `00198F08` | BoltStormSpell_Update | 2 | update of spell kind 0x53 (update table D_0034BD68): charges until timer 0x40, then spawns 32 spells 0x54 (the bolt, BoltSpell_Init) with SPELL_DEF(0x2D) and plays 0x1FB three times |
| `00199660` | BoltSpell_Init | 1 | Init of the kind whose update is ring_cast_k_update_bolt (init table D_0034BB30): binds the target and starts the spell 32 units back along its direction. |
| `00199718` | ring_cast_k_update_bolt | 0 | inherited from the handover, not reviewed |
| `00199760` | BoltSpell_Fly | 2 | State 0 of the bolt spell (D_0034C2C0[0]): runs the move step, draws two pulsing sprites (0x21, 0x22) that shrink over its last 16 frames; a hit (Spell_CheckHits) starts state 1 with timer 2. |
| `00199AE0` | BoltSpell_Burst | 2 | State 1 of the bolt spell (D_0034C2C0[1], entered from BoltSpell_Fly on a hit): a flash (0x22) and six sparks (0xC) spread round a full turn. |
| `00199D48` | player_w39_c_spell_init | 0 | inherited from the handover, not reviewed |
| `00199E08` | ring_cast_k_update_snare | 0 | inherited from the handover, not reviewed |
| `00199E40` | TargetSnareSpell_Grow | 1 | State 0 of the kind updated by ring_cast_k_update_snare (state table D_0034C2C8): scales its effects up over 120 frames, then hides and releases the target. |
| `00199FC8` | TargetSnareSpell_Strike | 1 | State 1 of the same kind: at timer 70 spawns the strike effects, tests the spell for hits (Spell_CheckHits) and flashes the screen. |
| `0019A288` | ring_cast_k_snare_flash | 0 | inherited from the handover, not reviewed |
| `0019A300` | ring_cast_k_snare_fade | 0 | inherited from the handover, not reviewed |
| `0019A3D0` | ring_cast_k_hide_target | 0 | inherited from the handover, not reviewed |
| `0019A3E0` | ring_cast_k_release_target | 0 | inherited from the handover, not reviewed |
| `0019A408` | WaveSpell_Init | 1 | init entry of spell kind 0x56 in the init table D_0034BB30; its state table D_0034C2D8 runs the wave states (spin emitters func_001A8888) |
| `0019A470` | ring_cast_k_update_wave | 0 | inherited from the handover, not reviewed |
| `0019A4A8` | ring_cast_k_wave_start | 0 | inherited from the handover, not reviewed |
| `0019A4C0` | WaveSpell_Fly | 2 | This state of the wave spell moves its projectiles and tests the target before calling WaveSpell_OrbitPointPair. |
| `0019A7E8` | WaveSpell_Gather | 2 | The wave spell's third state draws the orbiting pair closer to the target and emits bolts before advancing to state 3. |
| `0019ACD8` | WaveSpell_Strike | 1 | state 3 of the wave spell (state table D_0034C2D8): at timer 0x3C it adds the target health as hit damage and bursts particles, at 0x2D a second burst |
| `0019B610` | AuraSpell_Init | 3 | Starts a timed aura or takes over the previous active copy and refreshes the player aura timer. |
| `0019B808` | AuraSpell_SpawnGlow | 3 | The aura update passes an angle and opacity to place a glow around the player at a radius of 96 from the camera. |
| `0019B998` | AuraSpell_Hold | 3 | Holds this aura active by resetting the spell timer to two. |
| `0019B9A8` | AuraSpell_DoNothing | 2 | The empty function at the end of the aura group returns immediately. |
| `0019B9B0` | RingBind_Init | 2 | spell init table entry: on a free slot with a target within 2048 it snaps to the target centre, marks it (0x120) and starts state 0, else ends in state 3; ring_act_bind_update, the next function, runs its states, as ring_act_seal_init precedes ring_act_seal_update |
| `0019BA58` | ring_act_bind_update | 0 | inherited from the handover, not reviewed |
| `0019BB08` | RingBind_Strike | 2 | State 1 of the bind ring (D_0034C2F0[1]): hit tests at frames 0x38, 0x62, 0x94 (scale 0.2) and 0xC (0.4) with a sound on each hit, then state 2 (hold). |
| `0019BCD8` | ring_act_bind_hold | 0 | inherited from the handover, not reviewed |
| `0019BCE0` | ring_act_bind_fade | 0 | inherited from the handover, not reviewed |
| `0019BDB0` | ring_act_hide_target | 0 | inherited from the handover, not reviewed |
| `0019BDC0` | ring_act_release_target | 0 | inherited from the handover, not reviewed |
| `0019BDE8` | ring_act_seal_init | 0 | inherited from the handover, not reviewed |
| `0019BE90` | ring_act_seal_update | 0 | inherited from the handover, not reviewed |
| `0019BEC8` | RingSeal_Strike | 1 | State 0 of the seal ring (D_0034C300[0]): runs its effect over the timer, then sets state 1, spawns the seal effect and runs the hit test (scale 0.75), with a sound on a hit. |
| `0019BFA0` | RingSeal_Restrike | 1 | State 1 of the seal ring (D_0034C300[1]): runs its effect over the timer, then sets state 2 (hold), clears the hit record and runs the hit test again (scale 0.25), with a sound on a hit. |
| `0019C078` | ring_act_seal_hold | 0 | inherited from the handover, not reviewed |
| `0019C080` | ring_act_seal_fade | 0 | inherited from the handover, not reviewed |
| `0019C150` | ring_act_set_xy_velocity | 0 | inherited from the handover, not reviewed |
| `0019C1C8` | Spell_CalcPulseScale | 3 | Scale grows over the first 30 frames, then pulses by a 32-frame sine (same body as ui_menu_effect_calc_pulse_scale). |
| `0019C2A0` | Spell_FallAndSpawnImpact | 2 | Moves through menu_spell_move_gravity and spawns spell 0x10 (the impact ui_w36_j_spell_spawn_impact spawns) when it lands or its hit test passes. |
| `0019C3A0` | Spell_CenterOnOwnerBones | 2 | Places the spell midway between two bones (0x1A, 0x1D) of its owner and sparks between them while they are closer than 30; ends when the owner is gone. |
| `0019C610` | Spell_EmitSparkle | 2 | Every 8th frame spawns one particle at a random offset of up to 32 around the spell in palette colour 7. |
| `0019C7F8` | Spell_WanderToTarget | 2 | Turns toward the target point in its work area with a random wander that grows with the distance; ends on arrival, timeout or a hit (spawning the impact spell 0x10). |
| `0019CA20` | ring_act_steer_target | 0 | inherited from the handover, not reviewed |
| `0019CC70` | ring_act_check_target_timeout | 0 | inherited from the handover, not reviewed |
| `0019CCA8` | Spell_OrbitPointPair | 3 | Turns two angles in the spell work area each frame and writes the two opposite points at radius on the sphere they give round the spell. |
| `0019CE20` | ring_act_spawn_random_arc | 0 | inherited from the handover, not reviewed |
| `0019CF58` | Spell_EmitBeam | 2 | Spawns the beam particle (kinds 0xB/0x2B) from pos to target_pos in palette colour 4 unless they are closer than 50 (the body of player_w40_d_emit_beam_hit with other sizes). |
| `0019D090` | Spell_EmitScaledBeam | 2 | Spell_EmitBeam with the beam width scaled by a radius argument (radius * 0.15 / 5 across, radius / 16 deep), palette colour 4 at double strength; ring_act_spawn_random_arc draws its arcs with it |
| `0019D1F0` | player_w37_h_emit_floor_ring | 0 | inherited from the handover, not reviewed |
| `0019D5C0` | ring_cast_f_probe_max_height | 0 | inherited from the handover, not reviewed |
| `0019D620` | player_w50_d_emit_dual_burst | 0 | inherited from the handover, not reviewed |
| `0019D7A8` | Spell_BankWithTurn | 3 | Sets rot[2] to 0.9 of itself plus twice the wrapped yaw change since the last frame, and keeps the yaw for the next. |
| `0019DD48` | HoverOrbSpell_EmitSpirals | 3 | HoverOrbSpell_Land calls it during landing and it spawns type 0x29 and occasionally 0x2A at the orb position, both dispatched to spiral rise callbacks. |
| `0019E1D0` | ring_cast_f_place_target_a | 0 | inherited from the handover, not reviewed |
| `0019E3B0` | ring_cast_f_snap_to_ground_a | 0 | inherited from the handover, not reviewed |
| `0019E438` | ring_cast_f_calc_rear_offset | 0 | inherited from the handover, not reviewed |
| `0019E870` | ring_cast_f_place_target_b | 0 | inherited from the handover, not reviewed |
| `0019EA50` | ring_cast_e_snap_ground_pos | 0 | inherited from the handover, not reviewed |
| `0019EAD8` | ring_cast_e_check_ground_hit | 0 | inherited from the handover, not reviewed |
| `0019EB60` | ring_cast_e_get_target_scale | 0 | inherited from the handover, not reviewed |
| `0019EBC0` | Spell_EmitGyroRings | 2 | three ring particles (kind 0x17) at the spell on crossed axes (base, +90 degrees pitch, +90 degrees yaw) turning with the frame counter, each pulsing by its own sine and faded in over the first 60 frames |
| `0019EFC0` | ring_cast_e_emit_core_glow | 0 | inherited from the handover, not reviewed |
| `0019F158` | ring_cast_e_orbit_follow_a | 0 | inherited from the handover, not reviewed |
| `0019F440` | TrackSpell_EmitOrbitSparks | 2 | The tracking spell update calls this routine to emit four rotating sparks whose orbit radius depends on the target distance. |
| `0019F898` | TrackSpell_CheckTargetHit | 2 | Called by player_spell_track_update: 1 while the spell is outside frames 0x3D-0x2CF or its target spell is gone or unreachable, 2 when the two hit radii touch, else 0 (the body of player_w40_c_check_target_hit). |
| `0019F958` | ring_cast_e_detonate_target | 0 | inherited from the handover, not reviewed |
| `0019FA38` | ring_cast_e_orbit_follow_b | 0 | inherited from the handover, not reviewed |
| `0019FD10` | OrbSpell_SpawnRing | 2 | update step of the orb spell (player_spell_orb_update): four particles (kinds 0x80-0x83) on a turning ring of the work radius round the spell, faded in over 60 frames and out after 0x2D0, each with a glow and a trail link (func_00193300) while it has a target |
| `001A0148` | player_w40_c_check_target_hit | 0 | inherited from the handover, not reviewed |
| `001A0208` | ring_cast_e_emit_ring_wave | 0 | inherited from the handover, not reviewed |
| `001A0330` | Spell_EmitWaveRing | 2 | spawns a ground ring particle (kind 0x7E) at spell->pos whose radius grows with elapsed/180 and spins with the frame counter |
| `001A04D8` | Spell_EmitWaveSpark | 2 | spawns one particle (kind 0x21) at a random heading on a circle round the spell whose radius grows with elapsed/180 (up to 350), life 30 + elapsed/6; StormSpell_Charge runs it with Spell_EmitWaveRing |
| `001A06E0` | player_w33_d_emit_ring_burst | 0 | inherited from the handover, not reviewed |
| `001A07F8` | player_w33_d_noop | 0 | inherited from the handover, not reviewed |
| `001A0800` | player_w33_d_snap_target_to_floor | 0 | inherited from the handover, not reviewed |
| `001A0858` | player_w33_d_snap_pos_to_floor | 0 | inherited from the handover, not reviewed |
| `001A08E0` | player_w33_d_calc_cam_dist_atten | 0 | inherited from the handover, not reviewed |
| `001A0960` | Spell_EmitFloorSplash | 2 | spawns 16 particles (kind 0x57) 16 units off the given point at random headings and upward pitches, clipped at the floor below the point (the floorless Spell_EmitGroundSpray spawns 32) |
| `001A0C08` | player_w33_d_get_target_hp_ratio | 0 | inherited from the handover, not reviewed |
| `001A0C60` | player_w33_d_emit_target_aura | 0 | inherited from the handover, not reviewed |
| `001A0D90` | player_w33_d_get_target_scale | 0 | inherited from the handover, not reviewed |
| `001A0DF8` | player_w33_d_snap_to_target_center | 0 | inherited from the handover, not reviewed |
| `001A0E68` | Spell_EmitStarBurst | 1 | spawns 8 particles (kind 0x25) fanned round the roll axis at 45-degree steps, then one flash particle (kind 0x9E); TargetBoltSpell_Fly runs it on a hit |
| `001A10E0` | player_w35_b_emit_scatter_spark | 0 | inherited from the handover, not reviewed |
| `001A12C0` | Spell_EmitFloorSpin | 2 | spawns one particle (kind 0x74) at spell->pos with the floor height below it, tilting spell->rot[0] by -1 and spinning rot[1] by PI each call |
| `001A1490` | Spell_EmitFloorSpray | 2 | spawns 12 particles (kind 0x59) 50 units behind spell->pos along a randomly jittered heading, with the floor height below the spell |
| `001A1838` | player_w35_b_snap_to_target | 0 | inherited from the handover, not reviewed |
| `001A1880` | Spell_EmitGroundDust | 2 | spawns 2 particles (kind 0x58) at random points up to 128 round and 150 below the given point, then one particle (kind 0x89) at the point itself; SkySpell_Fall runs it at the spell position |
| `001A1B90` | Spell_EmitGroundRing | 2 | spawns 16 particles (kind 0xC) whose yaw steps round the circle, at the floor height of the given point; SkySpell_Fall runs it at its ground point |
| `001A1E10` | ring_cast_d_spawn_ripple_rings | 0 | inherited from the handover, not reviewed |
| `001A2000` | ring_cast_d_spawn_shockwave_rings | 0 | inherited from the handover, not reviewed |
| `001A21B8` | Spell_EmitGroundSpray | 2 | spawns 32 particles (kind 0x57) 16 units off the given point at random headings and upward pitches; SkySpell_Fall runs it at its ground point |
| `001A2438` | ring_cast_d_init_target_ground_pos | 0 | inherited from the handover, not reviewed |
| `001A24A8` | ring_cast_d_snap_pos_to_ground | 0 | inherited from the handover, not reviewed |
| `001A2528` | SkySpell_SpawnColumn | 1 | Called by the sky spell states; spawns one upright particle (kind 0x88) 600 below the given point, its height grown with the timer. |
| `001A26E8` | player_w40_d_emit_beam_hit | 0 | inherited from the handover, not reviewed |
| `001A2820` | PillarSpell_SpawnBurst | 1 | PillarSpell_Burst calls it once at timer 4 with the burst sounds; four expanding particles (kinds 0x8B, 0x1E) at the spell position and four random sparks (0x29) |
| `001A2BE0` | PillarSpell_SpawnBeam | 2 | PillarSpell_Burst calls this twice with opposing angles to aim a beam from below the spell to a point on its perimeter and spawn two glows there. |
| `001A2F58` | ring_cast_d_spawn_swirl_particle | 0 | inherited from the handover, not reviewed |
| `001A3190` | ring_cast_d_spawn_pillar_burst | 0 | inherited from the handover, not reviewed |
| `001A33B8` | ring_cast_d_spawn_aura_pulse | 0 | inherited from the handover, not reviewed |
| `001A36E0` | ring_cast_h_init_target_pos_a | 0 | inherited from the handover, not reviewed |
| `001A3738` | ring_cast_h_snap_pos_to_ground_a | 0 | inherited from the handover, not reviewed |
| `001A3A40` | DropSpell_SpawnShards | 1 | Called by DropSpell_Lift; spawns three particles (kind 0x58) at the spell, each turned by a random angle from the spell rotation reversed. |
| `001A3D00` | ring_cast_h_spawn_glow_a | 0 | inherited from the handover, not reviewed |
| `001A3EC0` | ring_cast_h_init_target_pos_b | 0 | inherited from the handover, not reviewed |
| `001A3F30` | ring_cast_h_snap_pos_to_ground_b | 0 | inherited from the handover, not reviewed |
| `001A40A0` | ring_cast_h_spawn_rings_a | 0 | inherited from the handover, not reviewed |
| `001A4710` | ring_cast_h_spawn_orb_a | 0 | inherited from the handover, not reviewed |
| `001A47B0` | VortexSpell_EmitSpinningPair | 2 | The vortex charge handler emits particles 0x91 and 0x92 with opposite rotations and a sine-scaled height. |
| `001A4BC8` | VortexSpell_SpawnSpark | 1 | Called by the vortex states; spawns one particle (kind 0x25) at a random point within 350 of the spell. |
| `001A4DC0` | ring_cast_c_snap_target_to_ground | 0 | inherited from the handover, not reviewed |
| `001A4E18` | ring_cast_c_snap_pos_to_ground | 0 | inherited from the handover, not reviewed |
| `001A5360` | ring_cast_c_calc_front_pos | 0 | inherited from the handover, not reviewed |
| `001A5BA0` | ring_cast_c_spawn_random_spark | 0 | inherited from the handover, not reviewed |
| `001A5DE0` | ring_cast_c_spawn_charge_orb | 0 | inherited from the handover, not reviewed |
| `001A5F00` | SnareSpell_SpawnLockSparks | 2 | called only by SnareSpell_SpawnLockBurst, once per burst particle: four small rising particles (kind 0xC) at the given point |
| `001A6140` | SnareSpell_SpawnLockBurst | 2 | ring_spell_snare_lock calls it once at timer 0x20 with the lock sounds; spawns 16 particles (kind 0x97) fanned round the point in front of the caster, each with a SnareSpell_SpawnLockSparks cluster |
| `001A64E8` | ring_w50_i_spawn_cast_flash | 0 | inherited from the handover, not reviewed |
| `001A65F0` | ring_cast_c_snap_target_floor | 0 | inherited from the handover, not reviewed |
| `001A6640` | ring_cast_c_snap_pos_floor | 0 | inherited from the handover, not reviewed |
| `001A6AD8` | ring_cast_b_emit_charge_ring | 0 | inherited from the handover, not reviewed |
| `001A6BA0` | ring_w50_g_update_orbit_pos | 0 | inherited from the handover, not reviewed |
| `001A7000` | TargetSnareSpell_SpawnBeam | 3 | The snare effect supplies a start, rotation and target point to spawn a beam from palette nine when their separation reaches 50 units. |
| `001A7418` | TargetSnareSpell_SpawnSpinRing | 1 | Called by TargetSnareSpell_Grow/Strike; spawns one particle (kind 0x8B) under the spell, turning with the frame counter, scaled by its arguments. |
| `001A7CA8` | ring_cast_b_sync_target_pos | 0 | inherited from the handover, not reviewed |
| `001A7CE0` | ring_cast_b_snap_pos_to_ground | 0 | inherited from the handover, not reviewed |
| `001A7D78` | TargetSnareSpell_SpawnRings | 1 | Called by TargetSnareSpell_Strike; spawns four flat particles (kinds 0x94, 0x23) at the spell in palette colours 4 and 5. |
| `001A8668` | TargetSnareSpell_SpawnSpark | 1 | Called by TargetSnareSpell_Strike; spawns one particle (kind 0x25) at a random point within 350 of the spell, 768 below it (as VortexSpell_SpawnSpark). |
| `001A8888` | WaveSpell_OrbitPointPair | 2 | Same body as Spell_OrbitPointPair on the wave spell work (turns spin_a/spin_b, places two opposite points round the spell); called only by the wave spell states WaveSpell_Fly and WaveSpell_Gather. |
| `001A8A00` | ring_cast_a_spawn_random_bolt | 0 | inherited from the handover, not reviewed |
| `001A8B38` | WaveSpell_EmitBeam | 2 | Spell_EmitBeam with spell palette 9: a beam particle (0xB/0x2B) from one point to another when they are 50 or more apart; called by the wave spell state WaveSpell_Fly. |
| `001A8C70` | Spell_EmitBoltBeam | 2 | Spell_EmitScaledBeam with palette 5: a beam particle scaled by a radius between two points 50 or more apart; called by ring_cast_a_spawn_random_bolt for its random bolts. |
| `001A8DC8` | ring_w37_g_spawn_floor_ripple | 0 | inherited from the handover, not reviewed |
| `001A91A8` | ring_cast_a_probe_max_height | 0 | inherited from the handover, not reviewed |
| `001A9210` | ring_cast_a_check_target_timeout | 0 | inherited from the handover, not reviewed |
| `001A9248` | RingBind_EmitStarBurst | 2 | RingBind_Strike calls it at each hit (timers 0x38/0x62/0x94); body is the Spell_EmitStarBurst shape: 24 rays, 12 sparks, flash, se 0x216 |
| `001A95C8` | RingBind_EmitFinalStarBurst | 2 | RingBind_Strike calls it at timer 0xC before the power-4 hit; longer-lived star burst (life 0x14, 32 sparks) of the same shape |
| `001A9948` | RingBind_EmitFlankingSparks | 1 | func_0019BA90 calls it every frame while the timer is 0x1F or more: a kind-1 spark and a kind-3 streak at 384 units to each side of the spell (yaw +/- HALF_PI) |
| `001AA0F8` | RingBind_EmitSparks | 1 | RingBind_Strike calls it every frame of its last phase: kind-1 sparks thrown to a random point 32..128 out on a sphere while the timer is under 13, three 0x29 flashes at timer 12 |
| `001AA4D8` | ring_cast_a_snap_to_target_center | 0 | inherited from the handover, not reviewed |
| `001AA548` | RingSeal_EmitStarBurst | 2 | RingSeal_Strike/Restrike call it when the seal lands; 40-ray star burst, 24 sparks, flash, se 0x216 |
| `001AA8E0` | RingSeal_EmitStrikeGlows | 2 | RingSeal_Strike calls it each frame with the timer: the two side glows (kind 0x76) of RingSeal_EmitSideGlows spinning and moving out by timer*50, a 0x29 flash every 4th frame |
| `001AAE40` | RingSeal_EmitRestrikeGlows | 2 | RingSeal_Restrike calls it each frame with the timer: the two side glows (kind 0x76) at a distance that grows with the timer, holds at 384, then swings back on the sine table |
| `001AB1C8` | RingSeal_EmitSideGlows | 1 | Called by ring_act_seal_hold with the timer: spawns two particles (kind 0x76) 32 above the spell, turned 90 degrees either side of its yaw, faded in over the first 60 frames. |
| `001AB410` | ring_cast_i_sync_target_pos | 0 | inherited from the handover, not reviewed |
| `001AB480` | SeekSpell_Init | 2 | Init table entry of the seek spell (its update and states are ring_cast_i_spell_a_update/_seek): offsets and binds the spell, 600-frame timer, random pitch and yaw. |
| `001AB540` | ring_cast_i_spell_a_update | 0 | inherited from the handover, not reviewed |
| `001AB5B0` | ring_cast_i_spell_a_seek | 0 | inherited from the handover, not reviewed |
| `001AB6C8` | SeekSpell_Chase | 2 | Seek spell state 1 (after ring_cast_i_spell_a_seek): runs the move step, then func_001B8AF0: lost target goes back to seeking with the saved timer, a reach starts state 2 with sound 0x1F5. |
| `001AB760` | SeekSpell_DestroyTarget | 2 | State 2 of the seek spell (after SeekSpell_Chase reaches its target spell): clears the target spell, stops its sound slot, and bursts 24 sparks (0x22) and 4 flashes (kind 1) at the spell. |
| `001ABB20` | FactionSpell_Init | 1 | Init table entry whose states are func_001ABBB8 (launch), func_001ABC48 (flight, blocked by target data flag 0x40) and func_001ABE20 (hit effect that calls effect_w29_b_set_spell_faction at frame 0x78): offsets and binds the spell, timer 10. |
| `001ABB70` | ring_cast_i_spell_b_update | 0 | inherited from the handover, not reviewed |
| `001ABBB8` | FactionSpell_Launch | 1 | State 0 of the faction spell: spawns cast effect 0xE at timer 10, then plays sound 0x1F4 and starts the flight state with a 201-frame timer (as MissileSpell_Launch). |
| `001ABC48` | FactionSpell_Fly | 2 | State 1 of the faction spell (state table D_0034C730): runs the move step and Spell_CheckHits; flying it leaves a trail particle (0x1C) turning with the frame counter, on a hit unless the target data has flag 0x40 it plays sound 0x205 and starts state 2 for 121 frames, otherwise it ends. |
| `001ABE20` | FactionSpell_RingTarget | 1 | State 2 of the faction spell: follows the target centre, draws a column of ring particles (0x17) over the target height that builds up and fades out over 120 frames, and calls effect_w29_b_set_spell_faction at frame 120. |
| `001AC158` | FactionPillarSpell_Init | 1 | Init table entry whose states are func_001AC1F0 (launch), func_001AC280 (flight, blocked by target data flag 0x20) and func_001AC4C8 (pillar of particles on the target, effect_w29_b_set_spell_faction at frame 0x78): offsets and binds the spell, timer 10. |
| `001AC1A8` | ring_cast_i_spell_c_update | 0 | inherited from the handover, not reviewed |
| `001AC1F0` | FactionPillarSpell_Launch | 1 | State 0 of the faction pillar spell: spawns cast effect 0xE at timer 10, then plays sound 0x1F4 and starts the flight state with a 201-frame timer (as MissileSpell_Launch). |
| `001AC280` | FactionPillarSpell_Fly | 2 | State 1 of the faction pillar spell (state table D_0034C740): as FactionSpell_Fly with two extra spark particles (0x22) and target data flag 0x20 blocking the hit. |
| `001AC4C8` | FactionPillarSpell_RingTarget | 1 | State 2 of the faction pillar spell: FactionSpell_RingTarget with the second probe and sine helpers, plus one tall particle (0x56) at the target each frame. |
| `001AC938` | ring_w49_j_init_bound_spell | 0 | inherited from the handover, not reviewed |
| `001AC988` | ring_w34_g_update_spell | 0 | inherited from the handover, not reviewed |
| `001AC9D0` | BoundSpell_Launch | 1 | State 0 of the spell that ring_w49_j_init_bound_spell inits (state table D_0034C750): spawns cast effect 0xE at timer 10, then the 141-frame flight state with sound 0x1FB (as MissileSpell_Launch). |
| `001ACA68` | BoundSpell_Fly | 2 | The bound spell checks hits in this movement state, enters the hold state on a damaging hit and takes state 3 on a blocked hit. |
| `001AD0E8` | BoundSpell_Hold | 1 | state 2 of the bound spell (D_0034C750), entered from the flight state on a hit with timer 0x3D: starts a looping se at timer 0x3C with 16 sparks, holds 60 frames with a glow, at timer 1 stops the loop, plays se 0x1F8 and throws 6 floor sparks |
| `001AD750` | ring_w49_j_emit_triple_ring | 0 | inherited from the handover, not reviewed |
| `001AD8F0` | ring_cast_g_spell_a_init | 0 | inherited from the handover, not reviewed |
| `001AD948` | ring_cast_g_spell_a_update | 0 | inherited from the handover, not reviewed |
| `001AD980` | LastingSpell_Launch | 1 | State 0 of the spell that ring_cast_g_spell_a_init inits (state table D_0034C760; its hit state lasts 901 frames): spawns cast effect 0xE at timer 10, then sound 0x1FB and the 181-frame flight state. |
| `001ADA10` | LastingSpell_Fly | 2 | State 1 of the lasting spell (state table D_0034C760): runs the move step, trail particles 0x5E and every 8 frames 0x5F; on a hit unless the target data has flag 0x80 or the spell already has a sibling it plays sound 0x1F5 and starts state 2 for 901 frames, otherwise state 4. |
| `001ADC70` | LastingSpell_HoldTarget | 1 | State 2 of the lasting spell (D_0034C760): rings the target with eight particles from ui_menu_effect_calc_radial_offset while the timer runs, bursts sparks round the target at 0x348 and ends when effect_w33_c_follow_target_center loses it |
| `001AE078` | LastingSpell_Burst | 1 | State 3 of the lasting spell (D_0034C760): spawns its eight particle kinds fanned over a 2 x 4 grid of directions, sized to the target |
| `001AE2B0` | LastingSpell_TurnBack | 1 | State 4 of the lasting spell (D_0034C760), entered when the hit finds no target: turns the spell round (yaw + PI, pitch negated) and spawns a burst, as WhirlSpell_TurnBack |
| `001AE440` | ring_cast_g_spell_b_init | 0 | inherited from the handover, not reviewed |
| `001AE490` | ring_cast_g_spell_b_update | 0 | inherited from the handover, not reviewed |
| `001AE4D8` | RankSpell_Launch | 1 | State 0 of the spell whose state table is D_0034C778 (init ring_cast_g_spell_b_init): spawns cast effect 0xE at timer 10, then plays sound 0x1F4 and starts the flight state for 101 frames (as FactionSpell_Launch) |
| `001AE568` | RankSpell_Fly | 2 | State 1 of the spell of D_0034C778: runs the move step and Spell_CheckHits, leaves a turning trail particle (0x1C) and two sparks (0x22); a 0x200 hit raises the target spell_rank to 600 through effect_w29_b_max_actor_rank, a hit then plays sound 0x205 and starts state 2 for 61 frames |
| `001AE7A0` | RankSpell_EncircleTarget | 2 | RankSpell_Fly enters this state on impact and the effect follows the target centre while spacing rings along its height. |
| `001AEC58` | ring_cast_g_spell_c_init | 0 | inherited from the handover, not reviewed |
| `001AED88` | LobSpell_Init | 1 | Init of a thrown spell: move speed 25, gravity 1, vertical speed 0, 300-frame timer; its update LobSpell_Fly sets the launch velocity at frame 300 and moves through the gravity step effect_spell_state_funcs[2] |
| `001AEDB8` | LobSpell_Fly | 1 | Update of the thrown spell LobSpell_Init sets up: at frame 300 sets the launch velocity (ring_w33_a_set_launch_vel), moves through the gravity step effect_spell_state_funcs[2], ends with SE 0x1773 on landing or on a Spell_CheckHits hit, else spawns its trail particle (kind 0x8E) |
| `001AEF18` | ring_w33_a_set_launch_vel | 0 | inherited from the handover, not reviewed |
| `001AEF90` | BurstShotSpell_Init | 1 | Init of the spell updated by func_001AEFC0: gravity 0.16, burst scale 1, vertical speed 0, 120-frame timer |
| `001AEFC0` | BurstShotSpell_Update | 1 | Moves the spell through the gravity step effect_spell_state_funcs[2] and Spell_CheckHits; at frame 120 spawns four sparks (kind 0xC) a quarter turn apart round it, sized by the burst scale set in BurstShotSpell_Init |
| `001AF2E8` | ring_w33_a_copy_particle_timer | 0 | inherited from the handover, not reviewed |
| `001AF320` | ring_w49_b_burst_spell_update | 0 | inherited from the handover, not reviewed |
| `001AF658` | ring_w33_a_init_beam_spell | 0 | inherited from the handover, not reviewed |
| `001AF668` | ring_w33_a_update_beam_spell | 0 | inherited from the handover, not reviewed |
| `001AF6A0` | ring_w33_a_beam_charge_update | 0 | inherited from the handover, not reviewed |
| `001AF730` | ring_w33_a_beam_fire_update | 0 | inherited from the handover, not reviewed |
| `001AF870` | Spell_EmitChargeFlashes | 1 | Called by ring_w33_a_beam_charge_update with a point before an actor: at timer 0x46, 0x41 and 0x2D spawns the flash and ring particles (0x19, 0x17, 0x21) of the charge |
| `001AFB30` | GroundSpiral_Init | 3 | The initialiser paired with the ground spiral update binds the target, probes for a floor and sets the initial duration to 400 frames. |
| `001AFBE0` | GroundSpiral_Update | 3 | The handler paired with GroundSpiral_Init moves along the ground, stops the looping sound when movement ends and spawns rising spirals at the current position. |
| `001B0270` | ui_panel_c_init_wind_blade | 0 | inherited from the handover, not reviewed |
| `001B0398` | WindBladeSpell_Update | 1 | Update between ui_panel_c_init_wind_blade and ui_panel_c_step_wind_blade (one retail unit): steps the blade with ui_panel_c_step_wind_blade, runs Spell_CheckHits, grows the SpellWorkDrift scale by 0.1 and spawns a spinning particle (kind 4) |
| `001B0510` | ui_panel_c_step_wind_blade | 0 | inherited from the handover, not reviewed |
| `001B0600` | ui_panel_c_init_tornado | 0 | inherited from the handover, not reviewed |
| `001B0650` | ui_panel_c_dispatch_tornado | 0 | inherited from the handover, not reviewed |
| `001B1198` | ui_panel_c_init_cyclone | 0 | inherited from the handover, not reviewed |
| `001B1200` | ui_panel_c_dispatch_cyclone | 0 | inherited from the handover, not reviewed |
| `001B1960` | ui_panel_c_init_gale | 0 | inherited from the handover, not reviewed |
| `001B19A8` | ui_panel_c_dispatch_gale | 0 | inherited from the handover, not reviewed |
| `001B2230` | ui_panel_b_bolt_a_init | 0 | inherited from the handover, not reviewed |
| `001B2280` | ui_panel_b_bolt_a_update | 0 | inherited from the handover, not reviewed |
| `001B2E28` | ui_panel_b_bolt_b_init | 0 | inherited from the handover, not reviewed |
| `001B2E78` | ui_panel_b_bolt_b_update | 0 | inherited from the handover, not reviewed |
| `001B3440` | ui_panel_b_bolt_c_init | 0 | inherited from the handover, not reviewed |
| `001B3498` | ui_panel_b_bolt_c_update | 0 | inherited from the handover, not reviewed |
| `001B39E0` | ui_panel_d_init_meteor | 0 | inherited from the handover, not reviewed |
| `001B3D80` | ui_panel_d_advance_pos | 0 | inherited from the handover, not reviewed |
| `001B3E70` | ui_panel_d_init_spark_burst | 0 | inherited from the handover, not reviewed |
| `001B42B0` | SparkShotSpell_Init | 1 | Init of the spell updated by func_001B42E0 (update table): gravity 0.16, burst scale 1, vertical speed 0, 120-frame timer, as BurstShotSpell_Init |
| `001B42E0` | SparkShotSpell_Update | 1 | Moves the spell through the gravity step and Spell_CheckHits; at frame 120 spawns four sparks (kind 0xC) at random headings from its position, sized by the burst scale |
| `001B4520` | ui_panel_d_init_pillar | 0 | inherited from the handover, not reviewed |
| `001B4538` | ui_panel_d_update_pillar | 0 | inherited from the handover, not reviewed |
| `001B4BE8` | ui_panel_d_init_core_orb | 0 | inherited from the handover, not reviewed |
| `001B4C38` | ui_panel_d_update_core_orb | 0 | inherited from the handover, not reviewed |
| `001B4DA8` | HaloBoltSpell_Init | 1 | Init table entry of the kind whose states (D_0034C838) launch it, fly it and end in a ring of 24 sprites: offsets it forward, binds the target, starts state 0 |
| `001B4DF8` | ui_w32_h_spell_update | 0 | inherited from the handover, not reviewed |
| `001B4ED0` | ui_w32_h_spell_fly | 0 | inherited from the handover, not reviewed |
| `001B5298` | ui_w32_f_spell_a_init | 0 | inherited from the handover, not reviewed |
| `001B52F0` | ui_w32_f_spell_a_update | 0 | inherited from the handover, not reviewed |
| `001B5568` | ui_w32_f_spell_b_init | 0 | inherited from the handover, not reviewed |
| `001B55E8` | CrawlSpell_Update | 3 | Calls CrawlSpell_Move, tests for hits and emits timed particle groups according to the movement result and frame counter. |
| `001B5C68` | CrawlSpell_Move | 2 | The crawl spell calls this step to move along its rotation, probe the floor and distinguish ground contact from leaving the height range. |
| `001B5E68` | ui_panel_a_release_effect | 0 | inherited from the handover, not reviewed |
| `001B6288` | HeldOrbSpell_Init | 1 | Init of the spell updated by HeldOrbSpell_Update: offsets it forward, binds the target, 200-frame timer, sets flag 0x10000 |
| `001B62E8` | HeldOrbSpell_Update | 1 | Holds the orb in front of its owner (ui_w36_j_spell_align_to_target) scaled by the charge at work 0x4C; at full charge it flies and spawns kind 0x10 on impact (ui_w36_j_spell_spawn_impact); at zero it ends |
| `001B6610` | BrightBoltSpell_Init | 1 | Init table entry of the kind whose states (D_0034C850) launch, fly and burst it: offsets it forward, binds the target, starts state 0 |
| `001B6660` | ui_panel_a_update_shield_b | 0 | inherited from the handover, not reviewed |
| `001B7230` | ui_panel_a_init_flame_orb | 0 | inherited from the handover, not reviewed |
| `001B74F0` | ui_panel_a_step_flame_orb | 0 | inherited from the handover, not reviewed |
| `001B75E0` | ui_panel_a_init_bolt | 0 | inherited from the handover, not reviewed |
| `001B77B8` | StarShotSpell_Init | 1 | Init of the spell updated by func_001B77E8 (update table): gravity 0.16, burst scale 1, vertical speed 0, 120-frame timer |
| `001B77E8` | StarShotSpell_Update | 1 | Moves the spell through the gravity step and Spell_CheckHits; at frame 120 spawns eight sparks (kind 0xC) an eighth turn apart round it, sized by the burst scale |
| `001B7B10` | ui_w35_e_noop_a | 0 | inherited from the handover, not reviewed |
| `001B7B18` | ui_w35_e_noop_b | 0 | inherited from the handover, not reviewed |
| `001B7B20` | ui_w35_e_noop_c | 0 | inherited from the handover, not reviewed |
| `001B7B28` | ui_w35_e_noop_d | 0 | inherited from the handover, not reviewed |
| `001B7B30` | ui_w35_e_noop_e | 0 | inherited from the handover, not reviewed |
| `001B7B38` | ui_w35_e_noop_f | 0 | inherited from the handover, not reviewed |
| `001B7B40` | ui_w35_e_noop_g | 0 | inherited from the handover, not reviewed |
| `001B7B48` | ui_w35_e_noop_h | 0 | inherited from the handover, not reviewed |
| `001B7B50` | ui_w35_e_noop_i | 0 | inherited from the handover, not reviewed |
| `001B7B58` | ui_w35_e_noop_j | 0 | inherited from the handover, not reviewed |
| `001B7B60` | ui_w35_e_noop_k | 0 | inherited from the handover, not reviewed |
| `001B7B68` | ui_w35_e_noop_l | 0 | inherited from the handover, not reviewed |
| `001B7B70` | ui_w35_e_noop_m | 0 | inherited from the handover, not reviewed |
| `001B7B78` | ui_w35_e_noop_n | 0 | inherited from the handover, not reviewed |
| `001B7B80` | ui_w35_e_ring_b_init | 0 | inherited from the handover, not reviewed |
| `001B7B90` | ui_w35_e_ring_b_update | 0 | inherited from the handover, not reviewed |
| `001B7D58` | ui_w34_j_spell_a_init | 0 | inherited from the handover, not reviewed |
| `001B8020` | ui_w34_j_spell_b_init | 0 | inherited from the handover, not reviewed |
| `001B8258` | ui_w34_j_spell_c_init | 0 | inherited from the handover, not reviewed |
| `001B85F0` | ui_w34_j_noop_a | 0 | inherited from the handover, not reviewed |
| `001B85F8` | ui_w34_j_noop_b | 0 | inherited from the handover, not reviewed |
| `001B8600` | ui_w34_j_noop_c | 0 | inherited from the handover, not reviewed |
| `001B8608` | ui_w34_j_noop_d | 0 | inherited from the handover, not reviewed |
| `001B8610` | ui_w34_j_noop_e | 0 | inherited from the handover, not reviewed |
| `001B8618` | ui_w34_j_noop_f | 0 | inherited from the handover, not reviewed |
| `001B8620` | ui_w34_j_noop_g | 0 | inherited from the handover, not reviewed |
| `001B8628` | ui_w34_j_noop_h | 0 | inherited from the handover, not reviewed |
| `001B8630` | ui_w34_j_noop_i | 0 | inherited from the handover, not reviewed |
| `001B8638` | ui_w34_j_noop_j | 0 | inherited from the handover, not reviewed |
| `001B8640` | ui_w34_j_noop_k | 0 | inherited from the handover, not reviewed |
| `001B8648` | ui_w34_j_noop_l | 0 | inherited from the handover, not reviewed |
| `001B86A8` | ui_menu_effect_noop_a | 0 | inherited from the handover, not reviewed |
| `001B86B0` | ui_menu_effect_clear_active_flag | 0 | inherited from the handover, not reviewed |
| `001B86B8` | ui_menu_effect_noop_b | 0 | inherited from the handover, not reviewed |
| `001B86C0` | SeekSpell_HoverAroundCaster | 2 | Eases the spell toward a point 384 units from the camera or its caster along its own angles, wobbling the angles; returns -1 when the caster is gone; called by the seek update of a seek-type spell |
| `001B8958` | SeekSpell_EmitGlow | 2 | Spawns the two glow sprites (kinds 0x62, 0x63) at the spell, scaled up over its first 60 frames; called every frame by SeekSpell_Chase |
| `001B8AF0` | SeekSpell_TrackTarget | 3 | Turns the spell toward its target spell; returns 1 and drops the target when it is gone or out of range of the camera, 2 when within 96 units, else 0 |
| `001B8BC0` | ui_menu_effect_sin_acos_a | 0 | inherited from the handover, not reviewed |
| `001B8C50` | ui_menu_effect_probe_max_a | 0 | inherited from the handover, not reviewed |
| `001B8CB0` | ui_menu_effect_check_target_flag40 | 0 | inherited from the handover, not reviewed |
| `001B8CD8` | ui_menu_effect_sin_acos_b | 0 | inherited from the handover, not reviewed |
| `001B8D68` | ui_menu_effect_probe_max_b | 0 | inherited from the handover, not reviewed |
| `001B8DC8` | ui_menu_effect_check_target_flag20 | 0 | inherited from the handover, not reviewed |
| `001B8DF0` | ui_menu_effect_calc_radial_offset | 0 | inherited from the handover, not reviewed |
| `001B8F18` | ui_menu_effect_probe_bounds | 0 | inherited from the handover, not reviewed |
| `001B8F58` | ui_menu_effect_has_active_sibling | 0 | inherited from the handover, not reviewed |
| `001B8FC8` | ui_menu_effect_check_target_flag80 | 0 | inherited from the handover, not reviewed |
| `001B8FF0` | ui_menu_effect_sin_acos_c | 0 | inherited from the handover, not reviewed |
| `001B9080` | ui_menu_effect_probe_max_c | 0 | inherited from the handover, not reviewed |
| `001B90E0` | ui_menu_effect_aim_player_bones | 0 | inherited from the handover, not reviewed |
| `001B9268` | ui_menu_effect_step_back_by_rot | 0 | inherited from the handover, not reviewed |
| `001B9338` | Spell_BlendCycleColor | 3 | Writes into color the blend of two neighbouring entries of spell_color_cycle chosen by the spell timer (20 frames per step, 60 per cycle) |
| `001B9458` | Spell_EmitSpark | 2 | Spawns one particle (kind 1) with fixed warm colours at a random point 32-128 units around the spell, life 15-19; spark spells call it each frame |
| `001B96C0` | Spell_EmitPaletteSpark | 2 | Same spawn as Spell_EmitSpark but coloured from spell palette entry 0xA via menu_spell_get_palette_color |
| `001B9918` | ui_menu_effect_is_above_ground | 0 | inherited from the handover, not reviewed |
| `001B9938` | ui_menu_effect_snap_to_ground | 0 | inherited from the handover, not reviewed |
| `001B99B0` | ui_menu_effect_spawn_core_orb | 0 | inherited from the handover, not reviewed |
| `001B9A38` | ui_menu_effect_pulse_core_orb | 0 | inherited from the handover, not reviewed |
| `001B9DB0` | ui_menu_effect_calc_pulse_scale | 0 | inherited from the handover, not reviewed |
| `001B9E88` | ui_w36_j_spell_spawn_impact | 0 | inherited from the handover, not reviewed |
| `001B9F20` | ui_w36_j_spell_align_to_target | 0 | inherited from the handover, not reviewed |
| `001BA848` | Player_DrawDamageFlash | 3 | Draws a red fullscreen overlay with alpha derived from the damage timer, applies the camera kick and decrements the timer. |
| `001BA920` | Player_PoisonWobble | 2 | Its only caller runs it while status_timers[0] (poison) is nonzero; it rolls the camera on a 128-frame cycle of that timer, takes 2 HP at each peak and tints the screen |
| `001BAAA8` | ui_w28_j_draw_pulse_yellow | 0 | inherited from the handover, not reviewed |
| `001BAB00` | ui_w28_j_draw_pulse_magenta | 0 | inherited from the handover, not reviewed |
| `001BAB58` | Ui_DrawGreyPulse | 2 | When enabled, draws a fullscreen grey (0xA0) quad whose alpha pulses with the D_001FFB06 counter, like its neighbours ui_w28_j_draw_pulse_yellow/magenta |
| `001BABE8` | Actor_ApplyHitDamage | 3 | Subtracts the pending hit_damage from health, clamped so health does not go below zero |
| `001BAC18` | Actor_UpdateCulling | 2 | Hides an actor beyond its range_sq from the camera (flags 0x43, out-of-range callback once) and otherwise follows its stage model visibility, calling on_in_range when it comes back |
| `001BAD68` | ui_w29_g_sync_actor_model_flag | 0 | inherited from the handover, not reviewed |
| `001BADC8` | libdev_noop | 0 | inherited from the handover, not reviewed |
| `001BADD0` | ui_w29_g_reset_actor_and_update_range | 0 | inherited from the handover, not reviewed |
| `001BAE58` | Actor_UpdateRangeCallbacks | 2 | For every active actor slot, updates its range flag (actor_update_range_flag) and calls its out-of-range (unk_E0) or in-range callback; called from the stage reset |
| `001BAEE0` | actor_update_range_flag | 0 | inherited from the handover, not reviewed |
| `001BAF58` | Player_InitStats | 2 | Sets the new-game player state: level 1, next_exp from level_exp_table, 64 HP, no MP, default options, cleared element levels; then recomputes element power; called from System_Init |
| `001BB030` | Player_UpdateElemPower | 2 | Recomputes game_work_state.elem_power from elem_levels plus Ring_GetElemBonus of each equipped ring and Accessory_GetElemBonus of the equipped accessory, then copies it to unk_90 and sets ring_seen_bits for each owned ring; Player_InitStats calls it. |
| `001BB1D8` | Ring_GetElemBonus | 3 | Fills seven s16 with half of the ring definition elem_power values of ring_id |
| `001BB250` | Accessory_GetElemBonus | 3 | Fills seven s16 with half of ring_info_table[accessory_id].elem_power |
| `001BB2C8` | Damage_CalcAgainstActor | 2 | menu_spell_apply_actor_damage calls it after filling the attacker and actor target records; it sums the attack powers against the target stats (time-of-day element bonus) into craft_preview_result.damage and rolls the status effects into the target status timers. |
| `001BB750` | Damage_CalcAgainstPlayer | 2 | menu_spell_apply_player_damage calls it after filling the player target record; the same damage sum as Damage_CalcAgainstActor with the player aura timers (no damage, element 6 ignored, no status) and a minimum of 1. |
| `001BBC00` | Spell_CalcHealPower | 3 | HealSpell_Update and HealWaveSpell_Update pass the player stats and the spell element powers; returns the summed scaled positive powers / 0x1000 |
| `001BBD40` | craft_clear_preview | 0 | inherited from the handover, not reviewed |
| `001BBD78` | Stage_PushOverlayQueue | 2 | inserts kind + 1 at the front of GameWork.overlay_queue, moving it up if present, else shifting the others down; stage_shift_overlay_queue removes from the same queue |
| `001BBEB8` | player_award_enemy_exp | 0 | inherited from the handover, not reviewed |
| `001BBF40` | Player_GainExp | 3 | adds exp (x1.2 with mode flag 0x400), levels up while the gain reaches next_exp (level_exp_table): max HP/MP and element levels grow, Level up! message once |
| `001BC318` | RingForge_RollFromTrios | 3 | The forge screen passes six orb slots and this routine rolls one magic kind from each group of three before choosing the ring ID. |
| `001BC810` | RingForge_RollFromPool | 3 | The combine screen passes six orb slots and this routine draws twice from their combined weights and returns the resulting ring ID. |
| `001BCBF0` | craft_roll_variant | 0 | inherited from the handover, not reviewed |
| `001BCCF8` | player_add_hp | 0 | inherited from the handover, not reviewed |
| `001BCD30` | player_add_mp | 0 | inherited from the handover, not reviewed |
| `001BCD68` | Script_FillWords | 3 | stores the value into count consecutive words; the script VM clears a command slot and its work area with it |
| `001BCDA0` | Script_InitVms | 3 | points every script VM at the given code, clears its script id and first command, resets the run counter and rebinds the variable tables |
| `001BCE20` | Script_StartVm | 3 | Takes the first VM with no script, sets its target and script id, walks the code to the 0x190 label whose operand is the id and clears its 16 commands; returns the VM index (callers start stage and model scripts with it). |
| `001BCF48` | script_vm_is_active | 0 | inherited from the handover, not reviewed |
| `001BCF68` | Script_FindFreeCommandSlot | 3 | Scans the VM command array for the first zero opcode and sets the overflow flag and returns slot zero when all sixteen are occupied. |
| `001BCFB0` | script_vm_skip_op | 0 | inherited from the handover, not reviewed |
| `001BD158` | Script_RunVmCommands | 3 | Calls every non-paused command of a VM (opcode without bit 0x8000) through the three opcode handler tables and returns how many commands are active. |
| `001BD258` | save_w41_a_update_slots | 0 | inherited from the handover, not reviewed |
| `001BD370` | save_w41_a_step_vm | 0 | inherited from the handover, not reviewed |
| `001BD4C0` | Script_EvalCondition | 3 | evaluates the count comparisons of a script condition (float when either operand has type 6), joins them with or (mode 0) or and, stores the code pointer and returns the jump offset when false |
| `001BD790` | Script_EvalAssignment | 3 | Opcode 0x196 evaluates the terms of an integer or float expression and writes the result into one of three variable destinations. |
| `001BDAC0` | Script_ReadOperand | 3 | decodes one operand word by its low byte: immediate, or a table/local/global variable read; sets the VM error flag otherwise |
| `001BDB88` | save_w41_a_read_table_var | 0 | inherited from the handover, not reviewed |
| `001BDC08` | save_w41_a_read_global_var | 0 | inherited from the handover, not reviewed |
| `001BDC88` | save_w41_a_read_local_var | 0 | inherited from the handover, not reviewed |
| `001BDD08` | save_w41_a_write_table_var | 0 | inherited from the handover, not reviewed |
| `001BDD80` | save_w41_a_write_global_var | 0 | inherited from the handover, not reviewed |
| `001BDDF8` | save_w41_a_write_cur_local_var | 0 | inherited from the handover, not reviewed |
| `001BDE70` | save_w41_a_write_local_var | 0 | inherited from the handover, not reviewed |
| `001BDEE8` | Script_IssueCommand | 3 | Reads a command word (opcode high half, operand count low half), takes a free command slot, reads the operands into it and clears its step and state; the step loop calls it for every opcode it does not handle itself. |
| `001BE018` | save_w32_j_write_target_s32 | 0 | inherited from the handover, not reviewed |
| `001BE0B0` | save_w32_j_write_target_f32 | 0 | inherited from the handover, not reviewed |
| `001BE150` | script_op_nop | 0 | inherited from the handover, not reviewed |
| `001BE158` | script_op_wait | 0 | inherited from the handover, not reviewed |
| `001BE178` | script_op_run_async_task | 0 | inherited from the handover, not reviewed |
| `001BE1E0` | script_op_reset_state | 0 | inherited from the handover, not reviewed |
| `001BE250` | ScriptOp_StopAllVms | 3 | Command handler (clears its own opcode) that clears the script id and every command opcode of all 24 VMs. |
| `001BE2C8` | script_op_set_pair | 0 | inherited from the handover, not reviewed |
| `001BE2F8` | script_op_set_packed_pair | 0 | inherited from the handover, not reviewed |
| `001BE338` | script_op_get_packed_pair | 0 | inherited from the handover, not reviewed |
| `001BE380` | script_op_query_range_a | 0 | inherited from the handover, not reviewed |
| `001BE3D0` | script_op_query_range_b | 0 | inherited from the handover, not reviewed |
| `001BE420` | script_op_clear_flags | 0 | inherited from the handover, not reviewed |
| `001BE448` | script_op_set_range_params | 0 | inherited from the handover, not reviewed |
| `001BE488` | script_op_trigger_action_a | 0 | inherited from the handover, not reviewed |
| `001BE4B0` | script_op_trigger_action_b | 0 | inherited from the handover, not reviewed |
| `001BE4D8` | Script_LoadBgmPack | 2 | frees the stage BGM, reads CD entry 0x708 + args[0] into the arena, waits for the read, queues it as the BGM pack and waits for the load |
| `001BE5A0` | Script_LoadStageBgmPack | 2 | the Script_LoadBgmPack steps for the BGM pack the stage header names (bgm_kind) |
| `001BE678` | Script_PlayStream | 2 | starts stream slot args[0]/args[1] once, then waits for the stream command and resumes the stream |
| `001BE6D8` | script_op_stop_effect | 0 | inherited from the handover, not reviewed |
| `001BE700` | script_get_target_entity | 0 | inherited from the handover, not reviewed |
| `001BE770` | Script_BindModelTables | 2 | points script variable tables 1-4 at the stage, prop, actor and item model arrays; Script_InitVms calls it |
| `001BE7A0` | script_op_stop | 0 | inherited from the handover, not reviewed |
| `001BE7A8` | script_op_set_entity_state | 0 | inherited from the handover, not reviewed |
| `001BE830` | script_op_wait_entity_done | 0 | inherited from the handover, not reviewed |
| `001BE880` | script_op_enable_flag | 0 | inherited from the handover, not reviewed |
| `001BE898` | script_op_disable_flag | 0 | inherited from the handover, not reviewed |
| `001BE948` | script_op_fade_color_lerp | 0 | inherited from the handover, not reviewed |
| `001BE9C0` | ScriptOp_SetStageLayerAndCamera | 3 | Opcode 0x6C selects the texture table and active stage layer from its first argument, then sets camera position and two rotation components. |
| `001BEA20` | script_op_wait_input_mask | 0 | inherited from the handover, not reviewed |
| `001BEA40` | script_op_set_entity_sub_flag | 0 | inherited from the handover, not reviewed |
| `001BEAD0` | script_op_move_entity_to | 0 | inherited from the handover, not reviewed |
| `001BEB18` | Script_MoveCameraTo | 2 | sets PlayerRenderWork.cam_path (active, target args0-2, speeds), ramps the speed and turn speed by the distance and angle to the target, stops when the camera is within 1 of it (and facing the look-at point) or stuck for 600 frames |
| `001BEF10` | save_w32_i_clear_active | 0 | inherited from the handover, not reviewed |
| `001BEF18` | save_w32_i_eval_atan2 | 0 | inherited from the handover, not reviewed |
| `001BEF68` | save_w32_i_project_screen | 0 | inherited from the handover, not reviewed |
| `001BEFD8` | save_w32_i_set_camera_anchor | 0 | inherited from the handover, not reviewed |
| `001BF038` | Script_SwingBone | 2 | holds bone args[2] of the target entity from animation (skip_anim), moves its rot[0] by 2*args[3]/args[4] down for half of args[4] frames and up for the rest, then restores the angle |
| `001BF150` | save_w32_i_eval_rand_mod | 0 | inherited from the handover, not reviewed |
| `001BF198` | Script_ClearFadeColor | 2 | takes GameWork unk_21D/unk_21E from their values at the start down to zero over args[0] frames, then clears unk_21C: the reverse of script_op_fade_color_lerp |
| `001BF238` | save_w32_i_set_clock_pause | 0 | inherited from the handover, not reviewed |
| `001BF260` | save_w45_f_set_fov_scale | 0 | inherited from the handover, not reviewed |
| `001BF418` | ScriptOp_RestoreStageColors | 2 | Copies stage_fog_color back into stage_control and rebuilds the four GS clear RGBAQ words from stage_clear_color, both filled at stage load by func_00118FF8. |
| `001BF290` | Script_SetFogColor | 2 | writes args[0..2] as the RGB of the four GS clear RGBAQ registers and the three fog colour channels in StageSettings |
| `001BF590` | script_op_set_fog_range | 0 | inherited from the handover, not reviewed |
| `001BF5B0` | script_op_reset_fog_range | 0 | inherited from the handover, not reviewed |
| `001BF688` | ScriptOp_GetCameraDistanceSq | 3 | Writes the squared XZ distance from game_camera to the point in its first and third arguments to its output argument. |
| `001BF700` | ScriptOp_SetSavedCameraAnchor | 2 | Sets save_camera_anchor_backup from its operands, the copy script_op_apply_camera_anchor later makes the live anchor. |
| `001BF748` | script_op_apply_camera_anchor | 0 | inherited from the handover, not reviewed |
| `001BF7C8` | ScriptOp_OpenMenu | 2 | Sets GameWork.menu_request to 1, which main runs as the item and ring menu (func_0016E638 resets the menu pages), and finishes when the menu clears it. |
| `001BF808` | script_op_set_actor_motion | 0 | inherited from the handover, not reviewed |
| `001BF840` | ScriptOp_AdvanceEntityAnim | 2 | steps the target entity model with func_001132B0 once, then again until tex_ops_c_is_anim_finished when operand 2 is -1, else operand 2 minus one more times, all in one frame |
| `001BF8E0` | ScriptOp_SetLookAtTarget | 1 | Sets the target position and two speeds of the player_render_work look-at block from its operands and marks it started. |
| `001BF940` | ScriptOp_ShowItemModel | 1 | points player_render_work.unk_F8 at stage_item_model_slots[operand 0], stores the slot in unk_160, sets unk_161 to 0xFF, pauses the clock and sets the camera anchor flag to 2 |
| `001BF990` | script_op_trigger_event_12a8c8 | 0 | inherited from the handover, not reviewed |
| `001BF9C0` | script_op_trigger_event_121720 | 0 | inherited from the handover, not reviewed |
| `001BF9E8` | script_op_start_dialog | 0 | inherited from the handover, not reviewed |
| `001BFA50` | ScriptOp_OpenShop | 2 | Sets GameWork.menu_request to 0xA, which main runs as the screen of func_001750F0 (item and weapon types, gems owned and needed), and finishes when it is cleared. |
| `001BFA90` | script_op_set_rumble | 0 | inherited from the handover, not reviewed |
| `001BFAC8` | ScriptOp_TurnViewToPoint | 3 | script command handler: copies the operand point into the scripted camera path look_at target with a turn acceleration, ends when the view faces the point, stalls, or after 2400 frames |
| `001BFEB8` | script_op_stop_actor_se | 0 | inherited from the handover, not reviewed |
| `001BFF20` | ScriptOp_ClearAuraTimers | 3 | Script opcode 0x8F clears the four player aura timers and then clears the command opcode. |
| `001BFF40` | script_op_noop_stub | 0 | inherited from the handover, not reviewed |
| `001BFF48` | ScriptOp_SpinPropX | 3 | Adds its angle operand (degrees, converted once) to rot[0] of a stage prop every frame, wrapping to -PI..PI, for the given number of frames. |
| `001BFFF8` | ScriptOp_SpinPropY | 3 | Adds its angle operand (degrees, converted once) to rot[1] of a stage prop every frame, wrapping to -PI..PI, for the given number of frames. |
| `001C00A8` | ScriptOp_SpinPropZ | 3 | Adds its angle operand (degrees, converted once) to rot[2] of a stage prop every frame, wrapping to -PI..PI, for the given number of frames. |
| `001C0158` | ScriptOp_SpinEntityX | 3 | Adds its angle operand (degrees, converted once) to rot[0] of the script target entity every frame, wrapping to -PI..PI, for the given number of frames. |
| `001C0208` | ScriptOp_SpinEntityY | 3 | Adds its angle operand (degrees, converted once) to rot[1] of the script target entity every frame, wrapping to -PI..PI, for the given number of frames. |
| `001C02B8` | ScriptOp_SpinEntityZ | 3 | Adds its angle operand (degrees, converted once) to rot[2] of the script target entity every frame, wrapping to -PI..PI, for the given number of frames. |
| `001C0368` | script_op_spawn_effect | 0 | inherited from the handover, not reviewed |
| `001C0418` | ScriptOp_SpawnParticle | 3 | Calls Particle_Spawn with its kind operands and position, velocity, scale and colour vectors built from the rest. |
| `001C04D8` | ScriptOp_SetParticleParams | 3 | Copies its eight integer operands into effect_particle_params and its eight float operands into effect_particle_extra. |
| `001C0570` | save_ui_a_camera_look_at_pos | 0 | inherited from the handover, not reviewed |
| `001C05E8` | ScriptOp_AimCameraAtEntity | 3 | Starts a camera aim at the script target entity position (minus a height operand) with ScriptCameraAim_Start, then steps it with ScriptCameraAim_Step. |
| `001C0690` | ScriptCameraAim_Start | 2 | Turns a delta from the camera into target pitch and yaw (atan2), stores per-frame steps scaled to the speed operand and returns 1 when the camera already points there. |
| `001C0900` | ScriptCameraAim_Step | 2 | Adds the aim command pitch and yaw steps to game_camera.rot each frame and snaps to the target when ScriptCameraAim_GetRemainingSq is within the tolerance operand. |
| `001C0A10` | save_ui_a_calc_accel_frames | 0 | inherited from the handover, not reviewed |
| `001C0A60` | save_ui_a_signf | 0 | inherited from the handover, not reviewed |
| `001C0A90` | ScriptCameraAim_GetRemainingSq | 2 | Returns the sum of the squared pitch and yaw differences, each wrapped to -PI..PI, between game_camera.rot and the aim command target angles. |
| `001C0B28` | ScriptOp_MoveEntityBy | 3 | Adds its three float operands to the script target entity position each frame for the given frame count, stepping the model when its flag operand is set. |
| `001C0BB8` | ScriptOp_WalkEntityToPoint | 2 | turns the target entity toward the point in operands 8 and 9 by the operand 5 angle step, moves it forward by the operand 3 speed with operand 2 and 4 ramp-ups, inside the operand 10 radius slides it onto the point (mode 1) or stops (mode 2), ends after the operand 6 frame count |
| `001C0EE8` | ScriptOp_TurnEntityToCamera | 3 | Turns the script target entity yaw toward atan2 of the camera position over the given frames, then snaps to that yaw (the save_card_b_rotate_entity_yaw shape). |
| `001C10E0` | save_card_b_rotate_entity_yaw | 0 | inherited from the handover, not reviewed |
| `001C12D0` | save_ui_a_deg_to_rad | 0 | inherited from the handover, not reviewed |
| `001C1310` | save_ui_a_set_random_unit | 0 | inherited from the handover, not reviewed |
| `001C1378` | save_card_b_get_entity_bone_pos | 0 | inherited from the handover, not reviewed |
| `001C1420` | save_card_b_eval_sin | 0 | inherited from the handover, not reviewed |
| `001C14C0` | save_card_b_eval_cos | 0 | inherited from the handover, not reviewed |
| `001C1560` | save_card_b_cd_init | 0 | inherited from the handover, not reviewed |
| `001C1580` | save_card_b_cd_search_file | 0 | inherited from the handover, not reviewed |
| `001C15D0` | CdArchive_SeekEntry | 3 | Adds the archive base and directory length to the indexed entry sector before calling sceCdSeek. |
| `001C1610` | CdArchive_SeekSector | 3 | Sound_PlayStreamedChunk passes an absolute sector obtained from the voice file and the stream offset table, and this routine forwards it to sceCdSeek. |
| `001C1630` | save_card_b_cd_read_header | 0 | inherited from the handover, not reviewed |
| `001C16C0` | CdArchive_ReadEntry | 3 | sets the busy count and active entry, calls sceCdRead at the archive base LSN plus entry offset for the entry sector count into the buffer, optionally sceCdSync then clears the busy state |
| `001C17D0` | CdArchive_PollSync | 0 | inherited from the handover, not reviewed |
| `001C17F0` | CdArchive_UpdateRead | 0 | inherited from the handover, not reviewed |
| `001C1880` | CdArchive_WaitAll | 0 | inherited from the handover, not reviewed |
| `001C18C8` | McSave_InitWork | 0 | inherited from the handover, not reviewed |
| `001C1928` | McSave_UpdateScreen | 2 | called each frame by the save and load menus; clears the busy icon, runs the handler for mc_save_work.current_op, draws the Load/Save Data failed prompt, pumps sceMcSync and returns -1 on cancel, 1 when finished |
| `001C1CA8` | McSave_CheckDirectory | 2 | returns 10000 for no card, 20000 for a card of the wrong type, else requests the card directory with McSave_RequestDir and maps the libmc result to the next screen state, storing the file count |
| `001C1E38` | McSave_WatchPorts | 3 | It polls each port, marks a type 2 card before the directory request, records space including 100 KB per matching entry and alternates ports after each scan. |
| `001C20B0` | McSave_RequestCardInfo | 3 | It passes the current port and slot to sceMcGetInfo with the card type, free block and format fields as outputs. |
| `001C20E8` | McSave_CheckCard | 3 | first state of McSave_UpdateScreen: shows the Checking MEMORY CARD(PS2) prompt and maps the sceMcGetInfo result to the next screen state |
| `001C2258` | McSave_PollCardInfo | 2 | issues sceMcGetInfo through McSave_RequestCardInfo, returns -1 while it is pending, then the error screen state for a removed or changed card; called by the later card states |
| `001C2400` | McSave_RequestDir | 0 | inherited from the handover, not reviewed |
| `001C2440` | McSave_Noop | 0 | inherited from the handover, not reviewed |
| `001C2B10` | McSave_PickSlot | 2 | State 2 of McSave_UpdateScreen: polls the slot menu, stores choice - 1 as active_slot and in load mode refuses a slot whose slot_to_dir is -1 (empty) |
| `001C2BB8` | McSave_ConfirmSlot | 3 | Draws the Save?/Load?/Overwrite? box with a Yes/No cursor; Yes returns state 4 (the save or load), No or cancel return state 2 (the slot list) |
| `001C2FC8` | McSave_CreateSlotDirectory | 3 | When the active slot has no directory it formats the numbered save path and returns the request status from sceMcMkdir. |
| `001C3030` | McSave_OpenWriteFile | 0 | inherited from the handover, not reviewed |
| `001C3060` | McSave_OpenReadFile | 0 | inherited from the handover, not reviewed |
| `001C3090` | McSave_WriteFile | 0 | inherited from the handover, not reviewed |
| `001C30C0` | McSave_ReadFile | 0 | inherited from the handover, not reviewed |
| `001C30F0` | McSave_CloseFile | 0 | inherited from the handover, not reviewed |
| `001C3CF0` | McSave_AskFormat | 3 | Shows MEMORY CARD(PS2) is not formatted. Do you wish to format? with a Yes/No cursor; Yes returns state 200 (the format), No or cancel state 300 |
| `001C3EE8` | McSave_AskCheckAgain | 3 | Shows MEMORY CARD(PS2) must be formatted to save. Check MEMORY CARD(PS2) again? with a Yes/No cursor; Yes returns state 0 (the card check), No or cancel -1 (leave) |
| `001C40F0` | McSave_FormatCard | 0 | inherited from the handover, not reviewed |
| `001C4240` | McSave_ShowCardSwitched | 3 | draws the MEMORY CARD(PS2) switched prompt (with Load failed, Validity of data not guaranteed or Check again) and returns the button result; state 1000 of McSave_UpdateScreen |
| `001C4390` | McSave_ShowCardRemoved | 2 | draws Please insert MEMORY CARD(PS2), No MEMORY CARD(PS2) detected or MEMORY CARD(PS2) removed by session state; states 2000 and 10000 of McSave_UpdateScreen |
| `001C44E8` | McSave_ShowFormatFailed | 0 | inherited from the handover, not reviewed |
| `001C4548` | McSave_ShowLoadFailed | 0 | inherited from the handover, not reviewed |
| `001C45A8` | McSave_ShowNoSavedData | 0 | inherited from the handover, not reviewed |
| `001C4608` | McSave_ShowInsertCard | 0 | inherited from the handover, not reviewed |
| `001C4668` | McSave_ShowNoCard | 0 | inherited from the handover, not reviewed |
| `001C46C8` | McSave_ShowNoSpace | 3 | draws the Not enough space for save / Min. 100KB needed prompt and returns -1 when the confirm button is pressed (state 30000 of McSave_UpdateScreen) |
| `001C4750` | McSave_DrawPromptBox | 0 | inherited from the handover, not reviewed |
| `001C47C0` | McSave_DrawColoredPromptBox | 0 | inherited from the handover, not reviewed |
| `001C4838` | SaveData_PackBuffer | 3 | zeroes stage_asset_buf_a and copies into it the same game state arrays SaveData_UnpackBuffer restores, then sets the valid byte; called by the save state before the file write |
| `001C49D0` | SaveData_UnpackBuffer | 0 | inherited from the handover, not reviewed |
| `001C4B40` | McSave_BuildIconSys | 3 | Prepares the icon.sys header, title with save slot and level, lighting, colours and three filenames in the buffer passed to McSave_WriteFile. |
| `001C4DF0` | McSave_CallbackStubA | 0 | inherited from the handover, not reviewed |
| `001C4DF8` | McSave_CallbackStubB | 0 | inherited from the handover, not reviewed |
| `001C4E00` | McSave_UpdateUnformat | 2 | one frame of the unformat session: runs McSave_RunUnformat while current_op is 0, polls sceMcSync, returns -1 once the unformat finished |
| `001C4E88` | McSave_UnformatCard | 0 | inherited from the handover, not reviewed |
| `001C4EB0` | McSave_RunUnformat | 3 | issues sceMcUnformat through McSave_UnformatCard, waits for sceMcSync, returns -1 on success and 3000 on an error result |
| `001C4F68` | MovieAlloc_Init | 0 | inherited from the handover, not reviewed |
| `001C4F88` | MovieAlloc_Alloc | 0 | inherited from the handover, not reviewed |
| `001C4FF0` | Movie_PlayFile | 0 | inherited from the handover, not reviewed |
| `001C5120` | Movie_RunStream | 0 | inherited from the handover, not reviewed |
| `001C5188` | Movie_PlayStream | 3 | the movie play loop (Sony ezmpeg playMpeg): reads the file into the read buffer, demuxes it, starts display and audio once both are preset, lets the pad skip after 16 frames, then flushes the decoder; called by Movie_RunStream between Movie_InitPlayback and Movie_StopPlayback |
| `001C53D0` | Movie_Yield | 0 | inherited from the handover, not reviewed (handover note: rotates EE ready thread queue for current priority) |
| `001C53D8` | Movie_InitPlayback | 3 | sets up everything Movie_StopPlayback tears down: read buffer, display, video and audio decoders, output buffer and field packets, idle and decode threads, the file ("File open error") and the vblank / GIF DMA handlers (Sony ezmpeg initAll) |
| `001C56F0` | Movie_StopPlayback | 0 | inherited from the handover, not reviewed |
| `001C5798` | Movie_IdleThread | 0 | inherited from the handover, not reviewed |
| `001C57B0` | Movie_DebugPrint | 0 | inherited from the handover, not reviewed (handover note: prints movie debug status message) |
| `001C57C0` | MovieAudio_Init | 0 | inherited from the handover, not reviewed (handover note: allocates IOP SPU2 ring buffer and initializes audio stream state) |
| `001C5840` | MovieAudio_Reset | 0 | inherited from the handover, not reviewed (handover note: mutes SPU2 movie audio channels and resets stream counters) |
| `001C5908` | MovieAudio_Delete | 0 | inherited from the handover, not reviewed (handover note: frees IOP SPU2 audio ring buffer) |
| `001C5928` | MovieAudio_BeginPut | 0 | inherited from the handover, not reviewed (handover note: returns up to two contiguous write spans in movie audio ring) |
| `001C59C8` | MovieAudio_EndPut | 0 | inherited from the handover, not reviewed (handover note: commits header or PCM bytes written to movie audio ring) |
| `001C5A48` | MovieAudio_IsPreset | 0 | inherited from the handover, not reviewed (handover note: returns whether IOP audio ring has received initial fill) |
| `001C5A60` | MovieAudio_Start | 0 | inherited from the handover, not reviewed (handover note: unmutes SPU2 channels and starts IOP audio block transfer) |
| `001C5B38` | MovieAudio_SendToIop | 0 | inherited from the handover, not reviewed (handover note: streams decoded movie PCM to IOP SPU2 ring buffer) |
| `001C5CD8` | MovieAudio_GetIopSpace | 0 | inherited from the handover, not reviewed (handover note: computes free 512-byte spans ahead of IOP play cursor) |
| `001C5D80` | MovieAudio_SendTwoAreas | 0 | inherited from the handover, not reviewed (handover note: transfers split EE PCM spans to split IOP ring spans) |
| `001C5EC8` | Movie_SendToIop | 0 | inherited from the handover, not reviewed (handover note: DMAs PCM block from EE to IOP memory via SIF) |
| `001C5F40` | MovieDisplay_Init | 0 | inherited from the handover, not reviewed (handover note: configures GS dual-field movie display environment) |
| `001C6158` | MovieDisplay_Delete | 0 | inherited from the handover, not reviewed (handover note: no-op movie display destructor) |
| `001C6160` | MovieDisplay_BuildFieldPackets | 3 | Builds the two GS field packets for a decoded movie picture, uploading its 16-by-16 macroblocks on the first field and selecting the sprite texture rectangle for each field. |
| `001C64F8` | MovieDisplay_ShowField | 0 | inherited from the handover, not reviewed (handover note: switches displayed movie field framebuffer) |
| `001C6530` | MovieDisplay_Clear | 0 | inherited from the handover, not reviewed (handover note: clears both GS movie field framebuffers to solid color) |
| `001C6660` | GsPacket_AddTexturedSprite | 0 | inherited from the handover, not reviewed (handover note: adds textured sprite PRIM/UV/XYZ2 commands) |
| `001C6720` | GsPacket_AddColorSprite | 0 | inherited from the handover, not reviewed (handover note: adds untextured colored sprite PRIM/RGBAQ/XYZ2 commands) |
| `001C67D0` | GsPacket_AddDmaTag | 0 | inherited from the handover, not reviewed (handover note: writes source-chain DMA tag) |
| `001C6828` | GsPacket_AddGifTag | 0 | inherited from the handover, not reviewed (handover note: writes GIF tag) |
| `001C6880` | GsPacket_AddReg | 0 | inherited from the handover, not reviewed (handover note: writes A+D GS register setting) |
| `001C68B0` | GsPacket_AddTexflush | 0 | inherited from the handover, not reviewed (handover note: writes GS TEXFLUSH A+D pair) |
| `001C68D0` | GsPacket_AddTex1 | 0 | inherited from the handover, not reviewed (handover note: writes GS TEX1_1 A+D pair) |
| `001C6938` | GsPacket_AddTex0 | 0 | inherited from the handover, not reviewed (handover note: writes GS TEX0_1 A+D pair) |
| `001C69D8` | GsPacket_AddPrim | 0 | inherited from the handover, not reviewed (handover note: writes GS PRIM A+D pair) |
| `001C6A60` | GsPacket_AddUv | 0 | inherited from the handover, not reviewed (handover note: writes GS UV A+D pair) |
| `001C6A90` | GsPacket_AddRgbaq | 0 | inherited from the handover, not reviewed (handover note: writes GS RGBAQ A+D pair) |
| `001C6AE0` | GsPacket_AddXyz2 | 0 | inherited from the handover, not reviewed (handover note: writes GS XYZ2 A+D pair) |
| `001C6B18` | GsPacket_AddFrame | 0 | inherited from the handover, not reviewed (handover note: writes GS FRAME_1 A+D pair) |
| `001C6B60` | GsPacket_AddTest | 0 | inherited from the handover, not reviewed (handover note: writes GS TEST_1 A+D pair) |
| `001C6BD8` | GsPacket_AddScissor | 0 | inherited from the handover, not reviewed (handover note: writes GS SCISSOR_1 A+D pair) |
| `001C6C18` | GsPacket_AddXyOffset | 0 | inherited from the handover, not reviewed (handover note: writes GS XYOFFSET_1 A+D pair) |
| `001C6C48` | GsPacket_AddPrmodecont | 0 | inherited from the handover, not reviewed (handover note: writes GS PRMODECONT A+D pair) |
| `001C6C70` | GsPacket_AddPrmode | 0 | inherited from the handover, not reviewed (handover note: writes GS PRMODE A+D pair) |
| `001C6CE8` | GsPacket_AddClamp | 0 | inherited from the handover, not reviewed (handover note: writes GS CLAMP_1 A+D pair) |
| `001C6D48` | GsPacket_AddBitbltbuf | 0 | inherited from the handover, not reviewed (handover note: writes GS BITBLTBUF A+D pair) |
| `001C6D78` | GsPacket_AddTrxpos | 0 | inherited from the handover, not reviewed (handover note: writes GS TRXPOS A+D pair) |
| `001C6DA8` | GsPacket_AddTrxreg | 0 | inherited from the handover, not reviewed (handover note: writes GS TRXREG A+D pair) |
| `001C6DD8` | GsPacket_AddTrxdir | 0 | inherited from the handover, not reviewed (handover note: writes GS TRXDIR A+D pair) |
| `001C6E00` | Movie_SendGifChain | 0 | inherited from the handover, not reviewed (handover note: starts GIF channel 2 chain DMA transfer) |
| `001C6E30` | Movie_VblankHandler | 0 | inherited from the handover, not reviewed (handover note: movie vblank callback presenting decoded field packets) |
| `001C6F50` | Movie_GifDmaHandler | 0 | inherited from the handover, not reviewed (handover note: movie GIF DMA end callback retiring displayed frame) |
| `001C6F90` | Movie_StartDisplay | 0 | inherited from the handover, not reviewed (handover note: waits for field flip and enables movie presentation) |
| `001C6FD0` | Movie_StopDisplay | 0 | inherited from the handover, not reviewed (handover note: disables movie picture presentation) |
| `001C6FE0` | Movie_VideoCallback | 0 | inherited from the handover, not reviewed (handover note: libmpeg video stream callback copying data and queueing PTS/DTS) |
| `001C7108` | Movie_AudioCallback | 0 | inherited from the handover, not reviewed (handover note: libmpeg audio stream callback copying PCM payload) |
| `001C71E0` | Movie_CopyTwoAreas | 0 | inherited from the handover, not reviewed (handover note: copies split source spans into split ring spans) |
| `001C7310` | MovieReadBuf_Init | 0 | inherited from the handover, not reviewed (handover note: initializes movie file read ring buffer) |
| `001C7328` | MovieReadBuf_Delete | 0 | inherited from the handover, not reviewed (handover note: no-op read ring destructor) |
| `001C7330` | MovieReadBuf_BeginPut | 0 | inherited from the handover, not reviewed (handover note: returns write pointer and free space in read ring) |
| `001C7360` | MovieReadBuf_EndPut | 0 | inherited from the handover, not reviewed (handover note: commits bytes written to read ring) |
| `001C73A8` | MovieReadBuf_BeginGet | 0 | inherited from the handover, not reviewed (handover note: returns read pointer and byte count in read ring) |
| `001C73F0` | MovieReadBuf_EndGet | 0 | inherited from the handover, not reviewed (handover note: consumes bytes read from read ring) |
| `001C7418` | Movie_LoadModule | 0 | inherited from the handover, not reviewed (handover note: loads IOP module with empty args and exits on error) |
| `001C7470` | Movie_OpenFileWithSize | 0 | inherited from the handover, not reviewed (handover note: opens file and queries byte size via sceLseek) |
| `001C7538` | MovieStream_GetBlockIndex | 0 | inherited from the handover, not reviewed (handover note: maps stream DMA address to 0x800-byte block index) |
| `001C7578` | Movie_SetD3Chcr | 0 | inherited from the handover, not reviewed (handover note: writes D3_CHCR while holding DMAC) |
| `001C75C0` | Movie_SetD4Chcr | 0 | inherited from the handover, not reviewed (handover note: writes D4_CHCR while holding DMAC) |
| `001C7608` | Movie_SetDmaTag | 0 | inherited from the handover, not reviewed (handover note: formats source-chain DMA tag) |
| `001C7630` | MovieStream_Init | 0 | inherited from the handover, not reviewed (handover note: initializes IPU video stream DMA ring and semaphore) |
| `001C77A8` | MovieStream_Reset | 0 | inherited from the handover, not reviewed (handover note: resets video stream DMA ring and tags) |
| `001C78A0` | MovieStream_BeginPut | 0 | inherited from the handover, not reviewed (handover note: returns up to two contiguous write spans in video stream ring) |
| `001C7988` | MovieStream_EndPut | 0 | inherited from the handover, not reviewed (handover note: commits written bytes to video stream ring) |
| `001C79D8` | MovieStream_AddDma | 0 | inherited from the handover, not reviewed (handover note: queues completed stream blocks for IPU DMA) |
| `001C7BD8` | MovieStream_StopDma | 0 | inherited from the handover, not reviewed (handover note: stops IPU/D4/D3 DMA and saves controller state) |
| `001C7CD8` | MovieStream_RestartDma | 0 | inherited from the handover, not reviewed (handover note: restores saved IPU/D4/D3 DMA state and resumes stream) |
| `001C7FF0` | MovieStream_Delete | 0 | inherited from the handover, not reviewed (handover note: halts video stream DMA and deletes semaphore) |
| `001C8040` | MovieStream_IsActive | 0 | inherited from the handover, not reviewed (handover note: returns whether video stream DMA is active) |
| `001C8080` | MovieStream_GetCount | 0 | inherited from the handover, not reviewed (handover note: returns unconsumed byte count in video stream ring) |
| `001C80D0` | MovieStream_Flush | 0 | inherited from the handover, not reviewed (handover note: pads partial final stream block to 0x800 bytes) |
| `001C8120` | MovieStream_IsStampAt | 0 | inherited from the handover, not reviewed (handover note: checks whether a queued timestamp spans stream offset) |
| `001C81C0` | MovieStream_TrimStamps | 0 | inherited from the handover, not reviewed (handover note: evicts or shortens overwritten timestamps) |
| `001C8388` | MovieStream_PutStamp | 0 | inherited from the handover, not reviewed (handover note: queues PTS/DTS timestamp for incoming video stream span) |
| `001C8460` | MovieStream_GetStamp | 3 | The MPEG timestamp callback asks this routine for the presentation and decode times of the queued region containing the current IPU read position. |
| `001C8600` | MovieOut_Init | 0 | inherited from the handover, not reviewed (handover note: initializes decoded movie picture output ring) |
| `001C8648` | MovieOut_Delete | 0 | inherited from the handover, not reviewed (handover note: no-op output ring destructor) |
| `001C8650` | MovieOut_Reset | 0 | inherited from the handover, not reviewed (handover note: resets movie output ring counters) |
| `001C8660` | MovieOut_IsFull | 0 | inherited from the handover, not reviewed (handover note: returns whether movie output ring is full) |
| `001C8678` | MovieOut_Commit | 0 | inherited from the handover, not reviewed (handover note: commits decoded picture slot and advances write index) |
| `001C8700` | MovieOut_GetWriteSlot | 0 | inherited from the handover, not reviewed (handover note: returns next writable MovieOutPicture slot or NULL) |
| `001C8748` | MovieOut_IsEmpty | 0 | inherited from the handover, not reviewed (handover note: returns whether movie output ring is empty) |
| `001C8758` | MovieOut_GetOldestTag | 0 | inherited from the handover, not reviewed (handover note: returns oldest queued MovieOutTag or NULL) |
| `001C87C0` | MovieOut_DropOldest | 0 | inherited from the handover, not reviewed (handover note: drops oldest queued movie output frame) |
| `001C87E0` | MovieVideo_Init | 0 | inherited from the handover, not reviewed (handover note: creates sceMpeg decoder, callbacks, and stream ring) |
| `001C88F8` | MovieVideo_SetDecodeMode | 0 | inherited from the handover, not reviewed (handover note: sets sceMpeg picture type decode mask) |
| `001C8900` | MovieVideo_SetStream | 0 | inherited from the handover, not reviewed (handover note: registers sceMpeg elementary stream callback) |
| `001C8920` | MovieVideo_BeginPut | 0 | inherited from the handover, not reviewed (handover note: returns writable spans in video decoder stream ring) |
| `001C8928` | MovieVideo_EndPut | 0 | inherited from the handover, not reviewed (handover note: commits bytes written to video decoder stream ring) |
| `001C8930` | MovieVideo_ResetState | 0 | inherited from the handover, not reviewed (handover note: resets video decoder state to running) |
| `001C8938` | MovieVideo_Delete | 0 | inherited from the handover, not reviewed (handover note: destroys stream ring and sceMpeg decoder) |
| `001C8970` | MovieVideo_Abort | 0 | inherited from the handover, not reviewed (handover note: signals video decode loop to abort) |
| `001C8980` | MovieVideo_GetState | 0 | inherited from the handover, not reviewed (handover note: returns current video decoder state) |
| `001C8988` | MovieVideo_SetState | 0 | inherited from the handover, not reviewed (handover note: updates video decoder state and returns previous) |
| `001C8998` | MovieVideo_PutStamp | 0 | inherited from the handover, not reviewed (handover note: queues PTS/DTS timestamp on video decoder stream) |
| `001C89D8` | MovieVideo_GetInputCount | 0 | inherited from the handover, not reviewed (handover note: returns pending byte count in decoder stream ring) |
| `001C89F8` | MovieVideo_GetInputSpace | 0 | inherited from the handover, not reviewed (handover note: returns free byte count in decoder stream ring) |
| `001C8A30` | MovieVideo_Flush | 0 | inherited from the handover, not reviewed (handover note: appends MPEG sequence end code and flushes stream) |
| `001C8B00` | MovieVideo_IsFlushed | 0 | inherited from the handover, not reviewed (handover note: checks if video input and reference buffers are empty) |
| `001C8B48` | MovieVideo_Main | 0 | inherited from the handover, not reviewed (handover note: video decode thread entry point) |
| `001C8BB8` | MovieVideo_DecodeAll | 0 | inherited from the handover, not reviewed (handover note: decodes MPEG frames until end or abort) |
| `001C8C80` | Movie_OnMpegError | 0 | inherited from the handover, not reviewed (handover note: libmpeg error callback printing diagnostic message) |
| `001C8CA8` | Movie_OnMpegNoData | 0 | inherited from the handover, not reviewed (handover note: libmpeg nodata callback pumping audio and queueing IPU DMA) |
| `001C8CE0` | Movie_OnMpegStopDma | 0 | inherited from the handover, not reviewed (handover note: libmpeg stop-DMA callback) |
| `001C8D08` | Movie_OnMpegRestartDma | 0 | inherited from the handover, not reviewed (handover note: libmpeg restart-DMA callback) |
| `001C8D30` | Movie_OnMpegBackground | 0 | inherited from the handover, not reviewed (handover note: libmpeg background callback) |
| `001C8D58` | Movie_OnMpegTimeStamp | 0 | inherited from the handover, not reviewed (handover note: libmpeg timestamp callback returning current PTS/DTS) |
| `001C8DA0` | MovieVideo_CopyTwoAreas | 0 | inherited from the handover, not reviewed (handover note: copies split source buffers into split ring buffers) |
| `001C8ED0` | Movie_PumpAudio | 0 | inherited from the handover, not reviewed (handover note: forwards waiting movie PCM samples to IOP audio) |
| `001C8EE0` | DebugPage_RunMode | 3 | Dispatches the stage model walk and light or fog tuning pages by mode, switching the active tuning page on controller input. |
| `001C92D0` | DebugPage_TuneLightMatrix | 3 | pad arrows rotate the 4x4 debug_tune_mask; held 0x1000/0x4000 add/subtract 0.001 to each selected element of D_001F5880, the matrix LightMatrix_BuildScaled copies |
| `001C9680` | DebugPage_TuneFog | 3 | The pad moves the debug cursor mask and adjusts the selected fog distances, colours and culling range before updating both clear buffers. |
| `001C9B18` | Vector_Copy | 3 | One lq/sq quadword copy from src to dst. |
| `001C9B28` | Vector_CopyQuadword | 3 | One lq/sq quadword copy from src to dst, a second copy of Vector_Copy. |
| `001C9B38` | Vu0_LoadMatrix | 3 | lqc2 of four rows into vf1-vf4, the matrix the projection functions of the unit multiply by. |
| `001C9B50` | Vu0_LoadLightDirections | 2 | lqc2 of three rows into vf5-vf7, which Vu0_LightColor multiplies the normal by and clamps at zero (the light directions). |
| `001C9B60` | Vu0_LoadLightColors | 2 | lqc2 of four rows into vf8-vf11, which Vu0_LightColor weights by the light amounts and adds as ambient (the light colors). |
| `001C9B78` | Vu0_LoadFogTerms | 2 | lqc2 of two vectors into vf12 and vf13, from which the fog projections build w as vf12.w + vf13.w / w. |
| `001C9B88` | Vu0_ProjectToScreen | 3 | Point times the vf1-vf4 matrix, divided by w (vdiv/vmulq) and converted with vftoi4: a screen position in 12.4 fixed point. |
| `001C9BF0` | Vu0_ProjectToScreenFog | 3 | Vu0_ProjectToScreen whose w is vf12.w + vf13.w / w (the fog value). |
| `001C9C58` | Vu0_ProjectToScreen3 | 3 | The Vu0_ProjectToScreen sequence for three points and three outputs, interleaved. |
| `001C9D00` | Vu0_ProjectToScreenFog3 | 3 | The Vu0_ProjectToScreenFog sequence for three points and three outputs, interleaved. |
| `001C9DB0` | Vu0_LightColor | 3 | Normal times vf5-vf7 clamped at zero (vmaxx), times vf8-vf11 plus ambient, times the vertex colour, vftoi0 into the output. |
| `001C9E28` | Vu0_LightColor3 | 3 | The Vu0_LightColor sequence for three normals and colours, interleaved. |
| `001C9EE8` | Matrix_Multiply | 3 | Four vmulax/vmadday/vmaddaz/vmaddw column products: dst = matrix * src for 4x4 matrices. |
| `001C9F60` | Vector_ApplyMatrix | 3 | One vmulax/vmadday/vmaddaz/vmaddw product: dst = matrix * src, four components. |
| `001C9F90` | Vector_MultiplyComponents | 3 | vmul.xyzw of the two vectors. |
| `001C9FA8` | Vector_ToFixed4 | 3 | vftoi4.xyzw: floats to integers with 4 fraction bits. |
| `001C9FB8` | Vector_ToInt | 3 | vftoi0.xyzw: floats to integers. |
| `001C9FC8` | Vector_FromFixed4 | 3 | vitof4.xyzw: integers with 4 fraction bits to floats. |
| `001C9FD8` | Vector_FromInt | 3 | vitof0.xyzw: integers to floats. |
| `001C9FE8` | Vector_Add | 3 | vadd.xyz of the two vectors. |
| `001CA000` | Vector_Add4 | 3 | vadd.xyzw of the two vectors. |
| `001CA018` | Vector_Subtract | 3 | vsub.xyz of the two vectors. |
| `001CA030` | Vector_Subtract4 | 3 | vsub.xyzw of the two vectors. |
| `001CA048` | Vector_Scale | 3 | vmulx.xyz of the vector by the float moved into a VU0 register. |
| `001CA060` | Vector_Scale4 | 3 | vmulx.xyzw of the vector by the float moved into a VU0 register. |
| `001CA078` | Vector_Cross | 3 | vopmula/vopmsub: the cross product of the two vectors. |
| `001CA090` | Vector_WeightedSum4 | 3 | vmulax/vmadday/vmaddaz/vmaddw.xyz of four vectors by the four components of weights. |
| `001CA0C0` | Vector_Normalize | 3 | Squared length, vsqrt, then 1 / length with vdiv and a multiply: the x, y, z of src scaled to length 1. |
| `001CA0F0` | Timer_Setup | 0 | inherited from the handover, not reviewed (handover note: configures EE timer registers and registers INTC handler) |
| `001CA170` | TextLog_LoadFont | 3 | Uploads the unit's 256x128 4-bit font image and its 8x2 palette with sceGsExecLoadImage, then sends a GIF packet over DMA channel 2. |
| `001CA370` | TextLog_SetWindow | 3 | Stores left/top/width/height/depth of the text window from its arguments, resets the colour to white and empties the text buffer. |
| `001CA408` | TextLog_PutChar | 3 | Writes one sprite (two corners with UV from the character code, colour and position) into the text packet and advances it. |
| `001CA4F0` | TextLog_SendGsRegs | 3 | Builds an A+D GIF packet of TEX0 (font and palette base), TEX1, PABE, ALPHA and other GS registers and sends it over DMA channel 2. |
| `001CA630` | TextLog_AppendV | 3 | vsprintf into a local buffer, then memcpy onto the end of the 0x800-byte log text, clipped at its size. |
| `001CA6B0` | TextLog_Printf | 3 | Varargs wrapper: va_start and a call to TextLog_AppendV with the format. |
| `001CA6E8` | TextLog_Flush | 3 | Walks the log text, places each character with TextLog_PutChar (newline and wrap at the window), sends the sprite packet and empties the log. |
| `001CA8B0` | TextLog_SetColor | 3 | Copies three ints from its argument into the log's red, green and blue. |
| `001CA8D8` | Pad_Read | 3 | Calls scePadRead into a local report and, when its status is 0, stores it with the held bits inverted; returns -1 when the pad type changed. |
| `001CA9A8` | Pad_StepRepeat | 3 | For each of the 16 buttons in repeat_mask, sets its repeated bit on the press and again each time its countdown (delay, then interval) runs out. |
| `001CAA58` | Pad_Init | 3 | Resets every pad slot's phase, mode and repeat state and returns scePadInit(mode). |
| `001CAAC0` | Pad_OpenPort | 3 | Marks the port/slot open and returns scePadPortOpen with the slot's DMA buffer. |
| `001CAB10` | Pad_Update | 3 | Per open port and slot: scePadGetState/GetReqState, the identify/mode-switch/actuator-align state machine (scePadInfoMode, SetMainMode, EnterPressMode, SetActAlign), reading and edge detection. |
| `001CB218` | Pad_GetState | 3 | Returns the slot's last scePadGetState result. |
| `001CB240` | Pad_GetRequestState | 3 | Returns the slot's last scePadGetReqState result. |
| `001CB268` | Pad_GetReport | 3 | Returns the address of the slot's report. |
| `001CB288` | Pad_GetButtons | 3 | Returns the slot report's held buttons. |
| `001CB2B0` | Pad_GetPressed | 3 | Returns the slot report's newly pressed buttons. |
| `001CB2D8` | Pad_GetRepeated | 3 | Returns the slot report's auto-repeated buttons. |
| `001CB300` | Pad_SetRepeat | 3 | Adds the buttons to the slot's repeat mask and sets delay and interval for each of them. |
| `001CB388` | Pad_ClearRepeat | 3 | Clears the buttons from the slot's repeat mask. |
| `001CB3C0` | Pad_SetActuators | 3 | Copies six actuator bytes into the slot (sent with scePadSetActDirect by Pad_Update). |
| `001CB410` | Pad_SetRumble | 3 | Sets actuator 0 (the small motor) on when power is non-zero and actuator 1 (the large motor) to power. |
| `001CB450` | Pad_RequestDigital | 3 | Sets the slot's requested mode to digital with the lock flag. |
| `001CB478` | Pad_RequestAnalog | 3 | When the pad can switch modes, sets its requested mode to analog with the lock flag and returns TRUE. |
| `001CB4C0` | Pad_RequestPressure | 3 | When the pad has pressure-sensitive buttons, sets its requested mode to pressure and returns TRUE. |
| `001CB500` | Pad_GetMode | 3 | Returns the slot's current mode. |
| `001CB528` | SoundDriver_Init | 3 | body (SDK calls and driver command ids): Starts the sound driver: binds its RPC service on the IOP, then resets the driver state, |
| `001CB750` | SoundDriver_ReleaseAll | 2 | body (SDK calls and driver command ids): Turns the sound output off, stops both streams (command 0x3030), frees every sequence and voice and |
| `001CB808` | SoundDriver_Remote | 3 | body (SDK calls and driver command ids): Sends a command and its arguments to the sound driver on the IOP (fssnd_Remote) and returns the |
| `001CB918` | SoundDriver_StartUpload | 3 | body (SDK calls and driver command ids): Starts sending size bytes at src to dest in IOP memory, 0x4000 bytes at a time (SoundDriver_StepUpload |
| `001CBA08` | SoundDriver_StepUpload | 3 | body (SDK calls and driver command ids): Keeps the upload SoundDriver_StartUpload started going: once the piece in flight has arrived it is |
| `001CBB48` | SoundDriver_EnableOutput | 3 | body (SDK calls and driver command ids): Turns the sound output on, once. |
| `001CBB88` | SoundDriver_DisableOutput | 3 | body (SDK calls and driver command ids): Turns the sound output off if it is on. |
| `001CBBC0` | SoundDriver_SetMono | 2 | body (SDK calls and driver command ids): Mono output (the sound option): tells the driver (command 0xC0, 0) and switches every loaded voice |
| `001CBD00` | SoundDriver_SetStereo | 2 | body (SDK calls and driver command ids): Stereo output (the sound option): tells the driver (command 0xC0, 1) and switches every loaded voice |
| `001CBE48` | SoundDriver_FindFreeVoice | 3 | body (SDK calls and driver command ids): The index of the first free voice, or -1 when all 16 are taken. |
| `001CBE90` | SoundDriver_LoadVoiceFiles | 2 | body (SDK calls and driver command ids): Loads a voice from files: the header file to its two IOP blocks and, if one is named, the sample file. |
| `001CC0C8` | SoundDriver_LoadVoice | 2 | body (SDK calls and driver command ids): Loads a voice from memory: header data to its two IOP blocks, sample data to sound memory. |
| `001CC348` | SoundDriver_LoadVoiceBuffered | 2 | body (SDK calls and driver command ids): Loads a voice from memory like SoundDriver_LoadVoice, but sends the sample data through a temporary |
| `001CC6A0` | SoundDriver_BindIopVoice | 2 | body (SDK calls and driver command ids): Sets up a free voice from data that is already on the IOP: its first header block and its |
| `001CC848` | SoundDriver_ResendVoiceSamples | 2 | body (SDK calls and driver command ids): Sets a voice's transfer channel and sends its samples from the IOP copy to sound memory again; |
| `001CC8B0` | SoundDriver_MoveVoiceSamples | 2 | body (SDK calls and driver command ids): Moves a voice's samples to spu_addr in sound memory (sent again from the IOP copy over channel) and |
| `001CC988` | SoundDriver_IsTransferDone | 2 | body (SDK calls and driver command ids): Asks the driver (command 0x80 without waiting) whether the sample transfer on a channel has finished; |
| `001CC9B0` | SoundDriver_FreeVoice | 2 | body (SDK calls and driver command ids): Frees a voice: its IOP sample copy and both header copies, then finds the end of the used sound memory |
| `001CCAB0` | SoundDriver_FreeSampleBuffer | 2 | body (SDK calls and driver command ids): Frees the IOP copy of a voice's samples, which is no longer needed once they are in sound memory; |
| `001CCB08` | SoundDriver_CompactMemory | 2 | body (SDK calls and driver command ids): Packs sound memory: sorts the voices by where their sample data sits, moves each one down |
| `001CCD98` | SoundDriver_SetVoiceAddress | 2 | body (SDK calls and driver command ids): Sets where in sound memory a voice's data goes. |
| `001CCDC0` | SoundDriver_SetVoicePriority | 2 | body (SDK calls and driver command ids): Sets the priority of a voice's synth port (command 0x1040). |
| `001CCDE0` | SoundDriver_SetVoiceMaxPolyphony | 2 | body (SDK calls and driver command ids): Sets how many SPU2 voices a voice's synth port may sound at once (command 0x1050). |
| `001CCE00` | SoundDriver_SetVoiceVolume | 2 | body (SDK calls and driver command ids): Sets a voice's volume (command 0x1060). 0, or -1 for a bad index or a free voice. |
| `001CCE58` | SoundDriver_SetVoiceMono | 2 | body (SDK calls and driver command ids): SoundDriver_SetMono for one voice and the sequences that play it: output off while the voice is |
| `001CCF60` | SoundDriver_SetVoiceStereo | 2 | body (SDK calls and driver command ids): SoundDriver_SetStereo for one voice and the sequences that play it. 0, or -1 if the driver refused. |
| `001CD068` | SoundDriver_LoadSequenceFile | 2 | body (SDK calls and driver command ids): Loads a sequence file to the IOP and hands it to the driver with the voice it plays (commands 0x1010, |
| `001CD1D0` | SoundDriver_LoadSequence | 2 | body (SDK calls and driver command ids): Loads a sequence from memory into the first free of the four sequence slots: allocates IOP memory for |
| `001CD360` | SoundDriver_BindIopSequence | 2 | body (SDK calls and driver command ids): Takes the first free sequence slot for sequence data already in IOP memory and hands it and its voice |
| `001CD468` | SoundDriver_FreeSequence | 2 | body (SDK calls and driver command ids): Frees a sequence's IOP memory; 0, or -1 if it held none or the free failed. |
| `001CD4C8` | SoundDriver_PlaySequence | 2 | body (SDK calls and driver command ids): Starts a sequence playing (command 0x2030). 0, or -1 with the output off, a bad index or an empty slot. |
| `001CD530` | SoundDriver_IsSequencePlaying | 2 | body (SDK calls and driver command ids): Whether a sequence is playing (command 0x2010); -1 for a bad index. |
| `001CD570` | SoundDriver_StopSequence | 2 | body (SDK calls and driver command ids): Stops a sequence (command 0x2040). 0, or -1 for a bad index or an empty slot. |
| `001CD5C8` | SoundDriver_PauseSequence | 2 | body (SDK calls and driver command ids): Pauses a sequence (command 0x2050). 0, or -1 for a bad index, an empty slot or a refusal. |
| `001CD620` | SoundDriver_ResumeSequence | 2 | body (SDK calls and driver command ids): Resumes a paused sequence (command 0x2060). 0, or -1 with the output off, a bad index, an empty slot or a refusal. |
| `001CD680` | SoundDriver_SetSequenceVolume | 2 | body (SDK calls and driver command ids): Sets a sequence's volume (command 0x1060). |
| `001CD6B8` | SoundDriver_NoteOn | 2 | body (SDK calls and driver command ids): Starts a note in slot `slot` on a voice: queues, in the command list SoundDriver_FlushCommands sends, |
| `001CD8D8` | SoundDriver_NoteOff | 2 | body (SDK calls and driver command ids): Ends the note in a slot: queues its note command with velocity 0 and marks the slot stopped. |
| `001CD9C8` | SoundDriver_SetNoteControl | 2 | body (SDK calls and driver command ids): Changes the note in slot `slot`: queues a 10-byte command, kind 0 its volume, 1 its pan (0x3F with mono |
| `001CDB60` | SoundDriver_ProgramChange | 2 | body (SDK calls and driver command ids): Queues a program change (0xC0 + channel, program) for a voice. 0; -1: output off, -2: the list is full. |
| `001CDC08` | SoundDriver_FlushCommands | 2 | body (SDK calls and driver command ids): Sends the queued note commands (sound_command_list, its byte count first) to the driver's buffer on the |
| `001CDCE0` | SoundDriver_OpenStreamFile | 2 | body (SDK calls and driver command ids): Opens a file as stream `stream & 1` (command 0x3000 with the file name), then gives the stream its |
| `001CDDA0` | SoundDriver_PlayStreamFile | 2 | body (SDK calls and driver command ids): Starts a stream (command 0x3040) and sends it the name of the file to play (command 0x30A0 + stream); |
| `001CDE58` | SoundDriver_SetStreamSector | 2 | body (SDK calls and driver command ids): Sets a stream to play straight from the disc (command 0x30C0). Returns the stream, or -1 on failure. |
| `001CDEA0` | SoundDriver_AddReverb | 2 | body (SDK calls and driver command ids): Stores reverb settings (mode, depths, delay, feedback) for SPU2 core 1 in the first free of the four |
| `001CDF78` | SoundDriver_FreeReverb | 2 | body (SDK calls and driver command ids): Frees a reverb slot; 0, or -1 for a bad index or a free slot. |
| `001CDFD0` | SoundDriver_ApplyReverb | 2 | body (SDK calls and driver command ids): Sends the settings of a reverb slot to the driver (command 0x40070), waiting for the call. |
| `001CE038` | SoundDriver_GetFileSize | 3 | body (SDK calls and driver command ids): Opens the file (retrying until it works), takes its size, and rounds it up to a multiple of 64. |
| `001CE0D8` | SoundDriver_LoadIopFile | 3 | body (SDK calls and driver command ids): Loads a file into IOP memory at addr (sceSifLoadIopHeap, retried until it works) and remembers the |
