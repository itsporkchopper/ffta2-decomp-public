#include "types.h"

extern s32 data_0212eb1c[];
extern s32 data_0212eb2c[];

void Bg_SetSubScroll(s32 i, s32 a, s32 b)
{
    data_0212eb1c[i] = a;
    data_0212eb2c[i] = b;
}
