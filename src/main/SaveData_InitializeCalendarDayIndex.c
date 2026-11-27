#include "types.h"
extern u8 *SaveData_GetMetadata(void);
void SaveData_InitializeCalendarDayIndex(void)
{
    SaveData_GetMetadata()[0x40] = 0x8c;
}
