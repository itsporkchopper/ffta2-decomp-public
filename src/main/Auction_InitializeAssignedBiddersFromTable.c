#include "types.h"

#pragma opt_strength_reduction off
extern void SystemData_LoadTable(s32 a, s32 b);
extern s32 SystemData_PollLoads(void);
extern void CallbackQueue_WaitForVBlanks(s32 a);
extern u8 *Auction_GetGroupRecord(s32 a);
extern void Auction_SetAssignedBidder(s32 i, u32 v);
extern void SystemData_FreeTable(s32 a);

void Auction_InitializeAssignedBiddersFromTable(void)
{
    u8 *e;
    s32 i;
    s32 one;
    SystemData_LoadTable(0x1b, 0x1b - 0x1c);
    one = 1;
    for (;;) {
        if (SystemData_PollLoads() != 0) break;
        CallbackQueue_WaitForVBlanks(one);
    }
    e = Auction_GetGroupRecord(0);
    i = 0;
    goto cond;
body:
    Auction_SetAssignedBidder(i, e[i * 0x1c + 6]);
    i++;
cond:
    if (i < 0x15) goto body;
    SystemData_FreeTable(0x1b);
}
