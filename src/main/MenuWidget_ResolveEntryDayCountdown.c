#include "types.h"
typedef struct { u8 p[0xb]; u8 month, day; u8 p2[4]; u8 dayCountdownCode, flagSetDayCountdownCode; } MenuEntryDayCountdownView;
extern u32 SaveData_ConvertClampedCalendarDateToDayIndex(u32 month, u32 day);
extern u32 SaveData_GetCalendarDayIndex(void);
s32 MenuWidget_ResolveEntryDayCountdown(MenuEntryDayCountdownView *entryDefinition, s32 flag)
{
    s32 dayCountdown;
    u32 targetDayIndex, calendarDayIndex;
    if (flag != 0) dayCountdown = entryDefinition->flagSetDayCountdownCode; else dayCountdown = entryDefinition->dayCountdownCode;
    switch (dayCountdown) {
    case 0:
        return 0;
    case 0xff:
        if (entryDefinition->month != 0) {
            u32 targetDay = entryDefinition->day;
            if (targetDay == 0) targetDay = 1;
            targetDayIndex = SaveData_ConvertClampedCalendarDateToDayIndex(entryDefinition->month, targetDay);
            calendarDayIndex = SaveData_GetCalendarDayIndex();
            if (targetDayIndex > calendarDayIndex) {
                dayCountdown = targetDayIndex - calendarDayIndex;
            } else {
                dayCountdown = 0xf0 - (calendarDayIndex - targetDayIndex);
            }
        }
        break;
    case 0xfe:
        return -1;
    case 0xfd:
        return -2;
    }
    return dayCountdown;
}
