#include "types.h"
extern u8 *SaveData_GetMetadata(void);
void func_020bd24c(u8 v)
{
    SaveData_GetMetadata()[0x44] = v;
}
