#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern void SaveData_GetByteVariable(int);
extern void Auction_GetAssignmentGroupIndex(void);
extern void Auction_GetSavedState(void);
extern int Auction_GetBidderListCount(void);
extern void SaveData_SetFlag(int, int);
extern int SaveData_GetFlag(int);

#define K(i) (*(s8 *)(gAuction.p + (i) * 0x118 + 0x127))

#pragma opt_strength_reduction off
void Auction_SetPresentBidderFlags(void)
{
    int i;
    SaveData_GetByteVariable(0x16);
    Auction_GetAssignmentGroupIndex();
    Auction_GetSavedState();
    i = 1;
    goto cond;
body:
    if (K(i) == 0xf) SaveData_SetFlag(0x6e0, 1);
    if (K(i) == 0x16) {
        SaveData_SetFlag(0x6e1, 1);
        SaveData_SetFlag(0x6e1 + 0xba, 1);
    }
    if (K(i) == 0xb) SaveData_SetFlag(0x6e1 - 0x14, 1);
    if (K(i) == 0x1f) SaveData_SetFlag(0x6e1 - 0x13, 1);
    if (!SaveData_GetFlag(0x4ca) && K(i) == 0x1d) SaveData_SetFlag(0x6e1 - 0x15, 1);
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
