#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
u8 SaveData_GetCalendarMonth(void)
{
    s32 calendarDayIndex = SaveData_GetMetadata()->calendarDayIndex;
    return (calendarDayIndex - 1) / 20 + 1;
}
