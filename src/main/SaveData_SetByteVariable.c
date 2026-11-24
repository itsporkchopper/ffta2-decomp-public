#include "types.h"
extern u8 *SaveData_GetFlagArray(void);
void SaveData_SetByteVariable(u32 a, u8 b)
{
    if (a > 0x257) a = 0x257;
    (SaveData_GetFlagArray() + a)[0x100] = b;
}
