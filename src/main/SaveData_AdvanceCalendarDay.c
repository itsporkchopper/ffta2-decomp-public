#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
extern void MenuWidget_AdvanceAllEntryCalendarStates(void);
void SaveData_AdvanceCalendarDay(void)
{
    SaveMetadata *saveMetadata = SaveData_GetMetadata();
    saveMetadata->calendarDayIndex++;
    if (saveMetadata->calendarDayIndex == 0xf1) SaveData_GetMetadata()->calendarDayIndex = 1;
    MenuWidget_AdvanceAllEntryCalendarStates();
}
