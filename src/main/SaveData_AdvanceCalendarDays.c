#include "types.h"
typedef struct { u8 p[0x9c]; u8 f9c : 1; u8 q[4]; u8 fa1; } S;
extern S *Auction_GetSavedState(void);
extern void SaveData_AdvanceCalendarDay(void);
extern s32 SaveData_GetCalendarMonth(void);
extern s32 SaveData_GetByteVariable(s32 n);
void SaveData_AdvanceCalendarDays(s32 n)
{
    S *s = Auction_GetSavedState();
    s32 k = 0xc3;
    u32 on = s->f9c;
    s32 i = 0;
    s32 k2 = k;
    s32 r;
    goto cond;
body:
    SaveData_AdvanceCalendarDay();
    if (SaveData_GetByteVariable(k2) != 0) {
        if (on == 0) {
            r = SaveData_GetByteVariable(k);
            if (r == SaveData_GetCalendarMonth()) {
                on = 1;
                s->fa1 |= 8;
            }
        } else {
            r = SaveData_GetByteVariable(0xc3);
            if (r != SaveData_GetCalendarMonth()) {
                on = 0;
                s->fa1 &= ~8;
            }
        }
    }
    i++;
cond:
    if (i < n) goto body;
}
