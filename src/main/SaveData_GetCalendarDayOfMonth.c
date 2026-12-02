#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
u8 SaveData_GetCalendarDayOfMonth(void)
{
    s32 calendarDayIndex = SaveData_GetMetadata()->calendarDayIndex;
    s32 dayOfMonth = calendarDayIndex % 20;
    if (dayOfMonth != 0) return dayOfMonth;
    return 20;
}
