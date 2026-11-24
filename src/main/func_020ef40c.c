#include "types.h"
extern u8 *SaveData_GetMetadata(void);
u8 func_020ef40c(void)
{
    return SaveData_GetMetadata()[0x40];
}
