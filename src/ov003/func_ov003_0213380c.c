#include "types.h"
extern u32 SaveData_GetFlag(u16 a);
u32 func_ov003_0213380c(u16 a)
{
    return SaveData_GetFlag(a + 0x4e0);
}
