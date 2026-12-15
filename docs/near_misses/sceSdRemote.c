/* Assembly comparison only. The receive-only command has no defined
   return value and some callers pass fewer arguments than the loop reads. */
#include "sdk/libsdr.h"
#include "sdk/stdarg.h"
#include "sdk/sifrpc.h"

/* Callback registrations in EE packets carry a 32-bit function address. */
typedef union {
    int value;
    SdrCallback notify;
    SdrChannelCallback channel;
} SdrRemoteWord;

static inline SdrCallback Sdr_GetCallbackInline(int value) {
    SdrRemoteWord word;

    word.value = value;

    return word.notify;
}

static inline SdrChannelCallback Sdr_GetChannelCallbackInline(int value) {
    SdrRemoteWord word;

    word.value = value;

    return word.channel;
}

int sceSdRemote(int mode, ...) {
    int command;
    int i;
    int result;
    sceSifEndFunc end = 0;
    va_list args;
    int *out;
    int reserved[4]; /* The retail stack includes one additional quadword. */

    (void)reserved;
    va_start(args, mode);
    command = va_arg(args, int);
    sound_remote_buffer[0] = (int)sound_remote_buffer;
    out = &sound_remote_buffer[1];
    for (i = 0; i < 6; i++) {
        *out++ = va_arg(args, int);
    }

    if (mode == 0) {
        end = sceSdrEndFunc;
        mode = 1;
    } else {
        mode = 0;
    }

    if (command == 0x8110) {
        if (sound_remote_buffer[1] == 0) {
            sceSdrCbA = Sdr_GetCallbackInline(sound_remote_buffer[2]);
        } else {
            sceSdrCbB = Sdr_GetCallbackInline(sound_remote_buffer[2]);
        }
    } else if (command == 0x8120) {
        sceSdrCbC = Sdr_GetCallbackInline(sound_remote_buffer[1]);
    } else if (command == 0x8160) {
        if (sound_remote_buffer[1] == 0) {
            sceSdrCbD = Sdr_GetChannelCallbackInline(sound_remote_buffer[2]);
            sceSdrCbG = sound_remote_buffer[3];
        } else {
            sceSdrCbE = Sdr_GetChannelCallbackInline(sound_remote_buffer[2]);
            sceSdrCbH = sound_remote_buffer[3];
        }
    } else if (command == 0x8170) {
        sceSdrCbF = Sdr_GetChannelCallbackInline(sound_remote_buffer[1]);
        sceSdrCbI = sound_remote_buffer[2];
    }

    if (command == 0x8130) {
        sceSifCallRpc(&sound_remote_client, sound_remote_buffer[1] | 0x8130, mode,
                (void *)sound_remote_buffer[2], sizeof(sound_remote_buffer), 0, 0, end,
                (void *)sound_remote_buffer[0]);
        result = sound_remote_buffer[0];
    } else if (command == 0x8140) {
        sceSifCallRpc(&sound_remote_client, sound_remote_buffer[1] | 0x8140, mode,
                sound_remote_buffer, sizeof(sound_remote_buffer), (void *)sound_remote_buffer[2],
                sizeof(sound_remote_buffer), end, (void *)sound_remote_buffer[2]);
    } else {
        sceSifCallRpc(&sound_remote_client, command, mode, sound_remote_buffer,
                sizeof(sound_remote_buffer), sound_remote_buffer, 16, end, sound_remote_buffer);
        result = sound_remote_buffer[0];
    }

    return result;
}
