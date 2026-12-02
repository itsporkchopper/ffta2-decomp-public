#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
void SaveData_InitializeCalendarDayIndex(void)
{
    SaveData_GetMetadata()->calendarDayIndex = 0x8c;
}
