#include "types.h"
extern u8 *SaveData_GetMetadata(void);
u8 SaveData_GetCalendarDayOfMonth(void)
{
    s32 v = SaveData_GetMetadata()[0x40];
    s32 m = v % 20;
    if (m != 0) return m;
    return 20;
}
