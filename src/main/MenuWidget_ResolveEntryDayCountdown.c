#include "types.h"
typedef struct { u8 p[0xb]; u8 b0b, b0c; u8 p2[4]; u8 b11, b12; } T;
extern u32 SaveData_ConvertClampedCalendarDateToDayIndex(u32 a, u32 b);
extern u32 SaveData_GetCalendarDayIndex(void);
s32 MenuWidget_ResolveEntryDayCountdown(T *t, s32 flag)
{
    s32 v;
    u32 a, b;
    if (flag != 0) v = t->b12; else v = t->b11;
    switch (v) {
    case 0:
        return 0;
    case 0xff:
        if (t->b0b != 0) {
            u32 s = t->b0c;
            if (s == 0) s = 1;
            a = SaveData_ConvertClampedCalendarDateToDayIndex(t->b0b, s);
            b = SaveData_GetCalendarDayIndex();
            if (a > b) {
                v = a - b;
            } else {
                v = 0xf0 - (b - a);
            }
        }
        break;
    case 0xfe:
        return -1;
    case 0xfd:
        return -2;
    }
    return v;
}
