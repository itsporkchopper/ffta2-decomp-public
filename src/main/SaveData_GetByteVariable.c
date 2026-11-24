#include "types.h"
extern u8 *SaveData_GetFlagArray(void);
u8 SaveData_GetByteVariable(u32 a)
{
    if (a > 0x257) a = 0x257;
    return (SaveData_GetFlagArray() + a)[0x100];
}
