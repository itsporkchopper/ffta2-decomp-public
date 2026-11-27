#include "types.h"

extern char abs_0000056d[];
extern char abs_0000061a[];
extern char abs_00000171[];
extern void SaveData_SetFlag(u32, s32);
extern void SaveData_SetByteVariable(u32, s32);

#pragma opt_lifetimes off
void EventScript_ResetSceneLocalVariablesAndFlags(void)
{
    u32 i;
    u32 lim;
    u32 m;
    u32 n;
    i = (u32)abs_0000056d;
    n = 0;
    lim = i + 0x1f;
    goto c1;
b1:
    SaveData_SetFlag(i, n);
    i = (u16)(i + 1);
c1:
    if (i <= lim) goto b1;
    i = (u32)abs_0000061a;
    n = 0;
    lim = i + 0x1f;
    goto c2;
b2:
    SaveData_SetFlag(i, n);
    i = (u16)(i + 1);
c2:
    if (i <= lim) goto b2;
    i = 0xc4;
    m = 0;
    goto c3;
b3:
    SaveData_SetByteVariable(i, m);
    i = (u16)(i + 1);
c3:
    if (i <= 0xe3) goto b3;
    i = (u32)abs_00000171;
    m = 0;
    goto c4;
b4:
    SaveData_SetByteVariable(i, m);
    i = (u16)(i + 1);
c4:
    if (i <= 0x190) goto b4;
}
