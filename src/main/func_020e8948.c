#include "types.h"
extern u32 SaveData_SetByteVariable(u32 a, u32 b);
u32 func_020e8948(u32 a, u32 b)
{
    return SaveData_SetByteVariable((u16)(a + 0xa9), (u8)b);
}
