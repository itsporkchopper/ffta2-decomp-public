#ifndef FFTA2_PAD_H
#define FFTA2_PAD_H

#include "types.h"

u16 Pad_GetHeld(void);
u16 Pad_GetPressed(void);
u16 Pad_GetRepeat(void);
u16 Pad_GetReleased(void);
void Pad_Init(void);
void Pad_Update(void);
void Pad_ClearPressed(void);
void Pad_Disable(void);

#endif
