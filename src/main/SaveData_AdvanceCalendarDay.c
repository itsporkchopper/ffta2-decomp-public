#include "types.h"
extern u8 *SaveData_GetMetadata(void);
extern void MenuWidget_AdvanceAllEntryCalendarStates(void);
void SaveData_AdvanceCalendarDay(void)
{
    u8 *p = SaveData_GetMetadata();
    p[0x40]++;
    if (p[0x40] == 0xf1) SaveData_GetMetadata()[0x40] = 1;
    MenuWidget_AdvanceAllEntryCalendarStates();
}
