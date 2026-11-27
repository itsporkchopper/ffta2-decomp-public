#include "types.h"
extern void SaveData_SetFlag(u32 a, u32 b);
extern void SaveData_SetByteVariable(u32 a, u32 b);
extern u32 SaveData_GetByteVariable(u32 a);
void SaveData_ApplyFlagAndByteVariableOperation(u32 a, u32 b, u32 c, u32 d, u8 e)
{
    s32 v;
    if (a != 0) SaveData_SetFlag(a, b);
    if (c == 0) return;
    switch (d) {
    case 0:
        SaveData_SetByteVariable(c, e);
        break;
    case 1:
        v = SaveData_GetByteVariable(c);
        v = v + e;
        if (v > 0xff) v = 0xff;
        SaveData_SetByteVariable(c, (u8)v);
        break;
    case 2:
        v = SaveData_GetByteVariable(c) - e;
        if (v < 0) v = 0;
        SaveData_SetByteVariable(c, (u8)v);
        break;
    }
}
