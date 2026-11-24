#include "types.h"
extern u8 *SaveData_GetMetadata(void);
void func_020ef3f8(void)
{
    SaveData_GetMetadata()[0x40] = 0x8c;
}
