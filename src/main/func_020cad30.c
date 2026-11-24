#include "types.h"
extern s32 SaveData_GetFlag(u32 a);
s32 func_020cad30(u32 n)
{
    return SaveData_GetFlag((u16)(n + 0x50));
}
