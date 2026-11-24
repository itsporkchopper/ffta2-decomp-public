#include "types.h"

extern s32 gSubBgScrollX[];
extern s32 gSubBgScrollY[];

void Bg_SetSubScroll(s32 i, s32 a, s32 b)
{
    gSubBgScrollX[i] = a;
    gSubBgScrollY[i] = b;
}
