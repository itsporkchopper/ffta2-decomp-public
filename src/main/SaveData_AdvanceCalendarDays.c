#include "save_data.h"

extern SaveAuctionState *Auction_GetSavedState(void);
extern void SaveData_AdvanceCalendarDay(void);
extern s32 SaveData_GetCalendarMonth(void);
extern s32 SaveData_GetByteVariable(s32 n);
void SaveData_AdvanceCalendarDays(s32 dayCount)
{
    SaveAuctionState *auctionState = Auction_GetSavedState();
    s32 k = 0xc3;
    u32 on = (u32)(auctionState->flagBytes[0] << 31) >> 31;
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
                auctionState->flagBytes[5] |= 8;
            }
        } else {
            r = SaveData_GetByteVariable(0xc3);
            if (r != SaveData_GetCalendarMonth()) {
                on = 0;
                auctionState->flagBytes[5] &= ~8;
            }
        }
    }
    i++;
cond:
    if (i < dayCount) goto body;
}
