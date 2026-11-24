#include "types.h"
extern u8 *SaveData_GetMetadata(void);
u8 func_020bd260(void)
{
    return SaveData_GetMetadata()[0x44];
}
