#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u32 *MenuWidget_GetSavedEntryRecord(u32 i)
{
    if (i >= 0x200) return 0;
    return (u32 *)(SaveData_GetMainBlock() + 0xa90 + 0x2000) + i;
}
