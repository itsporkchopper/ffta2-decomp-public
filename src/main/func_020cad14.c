#include "types.h"
extern void SaveData_SetFlag(u32 a, s32 b);
void func_020cad14(u32 n)
{
    SaveData_SetFlag((u16)(n + 0x50), 1);
}
