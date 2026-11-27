#include "types.h"

extern struct { u8 pad[0xb4]; u16 fb4; } gGraphicsActorFifteenPaletteTransformRecordTail;
extern struct { u8 pad[0x18]; u32 f18; } gGraphicsCurrentScreenFadeValues;

s32 Graphics_IsPaletteTransformComplete(void)
{
    return gGraphicsCurrentScreenFadeValues.f18 >= gGraphicsActorFifteenPaletteTransformRecordTail.fb4;
}
