#include "types.h"
extern u8 SaveData_GetCalendarDayIndex(void);
extern u8 SaveData_ConvertCalendarDateToDayIndex(u32, u32);
u8 SaveData_GetDaysUntilCalendarDate(u32 a, u32 b)
{
    u32 calendarDayIndex = SaveData_GetCalendarDayIndex();
    u32 r = SaveData_ConvertCalendarDateToDayIndex(a, b) + 0xf0 - calendarDayIndex;
    if (r >= 0xf0) r -= 0xf0;
    return r;
}
