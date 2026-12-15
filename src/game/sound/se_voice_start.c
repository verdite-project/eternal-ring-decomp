/* Starts a sound effect voice from the request in se_voice_scratch_ptr: maps the id through the
   stage table, takes a free slot and keys the note (plain, positional or positional with range). */
#include "common.h"
#include "game_work.h"
#include "game/item.h"
#include "game/sound.h"

s32 Sound_StartSeVoice(void) {
    SeSpatialResult spatial;
    SeVoiceSlot *slot;
    s32 index;
    s32 sound;
    s32 i;

    if (stage_control != NULL) {
        sound = stage_control->se_map[se_voice_scratch_ptr->se_id];
        if (sound == -1) {
            return 0x50;
        }
    } else {
        sound = se_voice_scratch_ptr->se_id - 1;
    }

    index = -1;
    for (i = 0; i < 63; i++) {
        if (se_voice_slots[i].active == 0) {
            index = i;
            slot = &se_voice_slots[i];
            break;
        }
    }

    if (index == -1) {
        return 0x51;
    }

    slot->pad_02 = 0;
    slot->pad_26 = 0;
    slot->pad_24 = 0;
    slot->pad_22 = 0;
    slot->pad_20 = 0;
    slot->timer = 0;
    slot->program = se_voice_scratch_ptr->program;
    slot->flags = se_voice_scratch_ptr->flags;
    slot->sound_id = se_voice_scratch_ptr->sound_id;
    if (sound / 10000 == 0) {
        slot->pitch = bgm_driver_state_alt->se_voice;
    } else {
        slot->pitch = bgm_driver_state_alt->stage_se_voice;
    }

    slot->channel = sound % 10000;
    slot->state = se_voice_scratch_ptr->state;
    switch (slot->state) {
    case 0:
        slot->volume = Sound_ScaleSeVolume(se_voice_scratch_ptr->sound_id);
        slot->note_key = SoundDriver_NoteOn(
                index, slot->pitch, 0, slot->channel, slot->program, slot->volume, 0, 0x3F);
        if (slot->note_key < 0) {
            return 0x52;
        }

        slot->active = 1;
        slot->playing = 1;
        break;
    case 1:
        if (se_voice_scratch_ptr->pos == NULL) {
            slot->pos = slot->local_pos;
            slot->local_pos[0] = se_voice_scratch_ptr->local_pos[0];
            slot->local_pos[1] = se_voice_scratch_ptr->local_pos[1];
            slot->local_pos[2] = se_voice_scratch_ptr->local_pos[2];
        } else {
            slot->pos = se_voice_scratch_ptr->pos;
        }

        slot->volume = Sound_ScaleSeVolume(Sound_ComputeSpatialMix(
                &game_camera, slot->pos, se_voice_scratch_ptr->range, slot->sound_id, &spatial));
        slot->pan = spatial.pan;
        slot->bend = spatial.bend;
        if (slot->volume == 0) {
            return 0x54;
        }

        slot->state = 0;
        slot->note_key = SoundDriver_NoteOn(index, slot->pitch, 0, slot->channel, slot->program,
                slot->volume, slot->bend, slot->pan);
        if (slot->note_key < 0) {
            return 0x52;
        }

        slot->active = 1;
        slot->playing = 1;
        break;
    case 2:
        if (se_voice_scratch_ptr->pos == NULL) {
            slot->pos = slot->local_pos;
            slot->local_pos[0] = se_voice_scratch_ptr->local_pos[0];
            slot->local_pos[1] = se_voice_scratch_ptr->local_pos[1];
            slot->local_pos[2] = se_voice_scratch_ptr->local_pos[2];
        } else {
            slot->pos = se_voice_scratch_ptr->pos;
        }

        slot->range = se_voice_scratch_ptr->range;
        slot->volume = Sound_ScaleSeVolume(Sound_ComputeSpatialMix(
                &game_camera, slot->pos, slot->range, slot->sound_id, &spatial));
        slot->pan = spatial.pan;
        slot->bend = spatial.bend;
        slot->note_key = SoundDriver_NoteOn(index, slot->pitch, 0, slot->channel, slot->program,
                slot->volume, slot->bend, slot->pan);
        if (slot->note_key < 0) {
            return 0x52;
        }

        slot->active = 1;
        slot->playing = 1;
        break;
    default:
        break;
    }

    return index;
}
