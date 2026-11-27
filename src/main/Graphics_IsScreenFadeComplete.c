#include "types.h"

extern struct { u8 pad[0x10]; s32 f10; s32 f14; } gGraphicsCurrentScreenFadeValues;
extern s32 gGraphicsScreenFadeSteps[];

s32 Graphics_IsScreenFadeComplete(s32 a)
{
    switch (a) {
    case 1:
    case 2:
        return gGraphicsScreenFadeSteps[a - 1] == 0;
    case 3:
        return gGraphicsCurrentScreenFadeValues.f10 == 0 && gGraphicsCurrentScreenFadeValues.f14 == 0;
    default:
        return 1;
    }
}
