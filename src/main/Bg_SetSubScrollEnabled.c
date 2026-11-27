#include "types.h"

extern u8 gSubBgScrollEnabled[];

void Bg_SetSubScrollEnabled(s32 i, u8 v)
{
    gSubBgScrollEnabled[i] = v;
}
