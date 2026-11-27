#include "types.h"
extern u8 *SaveData_GetMetadata(void);
u8 SaveData_GetSelectedMessageIndex(void)
{
    return SaveData_GetMetadata()[0x44];
}
