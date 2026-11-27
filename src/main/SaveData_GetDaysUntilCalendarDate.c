#include "types.h"
extern u8 SaveData_GetCalendarDayIndex(void);
extern u8 func_020ef4b4(u32, u32);
u8 SaveData_GetDaysUntilCalendarDate(u32 a, u32 b)
{
    u32 v = SaveData_GetCalendarDayIndex();
    u32 r = func_020ef4b4(a, b) + 0xf0 - v;
    if (r >= 0xf0) r -= 0xf0;
    return r;
}
