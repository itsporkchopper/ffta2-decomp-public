#include "types.h"
extern u8 *SaveData_GetMetadata(void);
u8 func_020ef450(void)
{
    s32 v = SaveData_GetMetadata()[0x40];
    return (v - 1) / 20 + 1;
}
