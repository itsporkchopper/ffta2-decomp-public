#include "types.h"
typedef struct { s32 year; s32 month; s32 day; } Date;
s32 RTC_GetDayOfWeek(Date *date) {
    s32 fullYear = date->year + 2000;
    s32 shiftedMonth = date->month - 2;
    s32 dayOfMonth = date->day;
    s32 century;
    s32 yearInCentury;
    s32 w;
    if (shiftedMonth < 1) {
        fullYear--;
        shiftedMonth += 12;
    }
    century = fullYear / 100;
    yearInCentury = fullYear % 100;
    w = dayOfMonth + (shiftedMonth * 26 - 2) / 10 + yearInCentury + yearInCentury / 4 + century / 4 + century * 5;
    return w % 7;
}
