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
    u32 lastFlagIndex;
    u32 variableValue;
    u32 flagValue;
    i = (u32)abs_0000056d;
    flagValue = 0;
    lastFlagIndex = i + 0x1f;
    goto c1;
b1:
    SaveData_SetFlag(i, flagValue);
    i = (u16)(i + 1);
c1:
    if (i <= lastFlagIndex) goto b1;
    i = (u32)abs_0000061a;
    flagValue = 0;
    lastFlagIndex = i + 0x1f;
    goto c2;
b2:
    SaveData_SetFlag(i, flagValue);
    i = (u16)(i + 1);
c2:
    if (i <= lastFlagIndex) goto b2;
    i = 0xc4;
    variableValue = 0;
    goto c3;
b3:
    SaveData_SetByteVariable(i, variableValue);
    i = (u16)(i + 1);
c3:
    if (i <= 0xe3) goto b3;
    i = (u32)abs_00000171;
    variableValue = 0;
    goto c4;
b4:
    SaveData_SetByteVariable(i, variableValue);
    i = (u16)(i + 1);
c4:
    if (i <= 0x190) goto b4;
}
