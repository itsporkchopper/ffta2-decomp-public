#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 pad2; s32 f8; u8 pad3[0x1c]; s32 f28; } gItemInfoState;
extern s32 MenuTransition_Start(s32, s32);

s32 ItemInfo_RequestItemTransition(s32 a, s32 b, s32 c)
{
    if (gItemInfoState.f28 != 0) return 0;
    gItemInfoState.f4 = a;
    if (b != 0 || gItemInfoState.f8 == 2) return MenuTransition_Start(7, c);
    if (gItemInfoState.f8 != 1) return 0;
    return MenuTransition_Start(0xf, c);
}