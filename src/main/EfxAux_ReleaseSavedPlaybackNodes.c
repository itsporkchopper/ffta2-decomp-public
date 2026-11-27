#include "types.h"

extern void func_020bcdbc(u8);
extern void func_02023118(u8);

void EfxAux_ReleaseSavedPlaybackNodes(s32 a)
{
    s32 i = 0;
    goto cond;
body:
    if (a == 0) func_020bcdbc(i);
    func_02023118(i);
    i++;
cond:
    if (i < 10) goto body;
}
