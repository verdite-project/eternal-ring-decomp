#ifndef ER_GAME_INPUT_H
#define ER_GAME_INPUT_H

#include "common.h"

s32 Pad_Init(s32 mode);
s32 Pad_OpenPort(s32 port, s32 slot);
void Pad_Update(void);
s32 Pad_GetState(s32 port, s32 slot);
s32 Pad_GetRequestState(s32 port, s32 slot);
s32 Pad_GetButtons(s32 port, s32 slot);
s32 Pad_GetPressed(s32 port, s32 slot);
s32 Pad_GetRepeated(s32 port, s32 slot);
void Pad_SetRepeat(s32 port, s32 slot, u16 buttons, u16 delay, u16 interval);
void Pad_ClearRepeat(s32 port, s32 slot, u16 buttons);
void Pad_SetActuators(s32 port, s32 slot, u8 *values);
void Pad_SetRumble(s32 port, s32 slot, s32 power);
void Pad_RequestDigital(s32 port, s32 slot, s32 lock);
s32 Pad_RequestAnalog(s32 port, s32 slot, s32 lock);
s32 Pad_RequestPressure(s32 port, s32 slot);
s32 Pad_GetMode(s32 port, s32 slot);
void GamePad_Init(void);
#endif
