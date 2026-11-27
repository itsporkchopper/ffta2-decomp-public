#include "types.h"
extern u8 *SaveData_GetMetadata(void);
u8 SaveData_GetCalendarDayIndex(void)
{
    return SaveData_GetMetadata()[0x40];
}
