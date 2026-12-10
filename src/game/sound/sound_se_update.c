#include "common.h"
#include "include_asm.h"
#include "game/item.h"
#include "game/sound.h"

void Sound_UpdateSeVoices(void) {
    SeSpatialResult spatial;
    SeVoiceSlot *slot;
    s32 i;
    SeVoiceSlot *slots;

    for (i = 0; i < 63; i++) {
        slots = se_voice_slots;
        slot = &slots[i];
        if (slot->active == 0) {
            continue;
        }

        switch (slot->state) {
        case 0:
            if (slot->flags != 1 && slot->timer > 10) {
                slot->active = 0;
                slot->playing = 0;
            }
            break;
        case 2:
            slot->volume = func_001768F0(&game_camera, slot->pos, slot->range, slot->sound_id,
                    &spatial);
            slot->volume = Sound_ScaleSeVolume(slot->volume);
            slot->pan = spatial.pan;
            slot->bend = spatial.bend;
            if (slot->volume <= 0) {
                slot->volume = 0;
            }
            if (slot->playing == 1) {
                if (slot->volume == 0) {
                    SoundDriver_NoteOff(slot->note_key);
                    slot->playing = 0;
                } else {
                    SoundDriver_SetNoteControl(0, slot->note_key, slot->volume);
                    SoundDriver_SetNoteControl(1, slot->note_key, slot->pan);
                    SoundDriver_SetNoteControl(2, slot->note_key, slot->bend);
                }
            } else if (slot->volume > 0) {
                slot->note_key = SoundDriver_NoteOn(i, slot->pitch, 0, slot->channel,
                        slot->program, slot->volume, slot->bend, slot->pan);
                if (slot->note_key >= 0) {
                    slot->playing = 1;
                }
            }
            break;
        case 100:
            slot->volume = slot->volume - 4;
            if (slot->volume < 4) {
                slot->volume = 0;
            }
            SoundDriver_SetNoteControl(0, slot->note_key, slot->volume);
            if (slot->volume == 0) {
                SoundDriver_NoteOff(slot->note_key);
                slot->active = 0;
                slot->playing = 0;
            }
            break;
        }

        if (slot->active != 0) {
            slot->timer++;
        }
    }
}
