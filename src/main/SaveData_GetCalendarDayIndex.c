#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
u8 SaveData_GetCalendarDayIndex(void)
{
    return SaveData_GetMetadata()->calendarDayIndex;
}
