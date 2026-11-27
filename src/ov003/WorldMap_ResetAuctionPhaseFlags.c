#include "types.h"

typedef struct F { u8 f0 : 1; u8 f1 : 1; u8 rest : 6; } F;
extern u8 *Auction_GetSavedState(void);
extern u32 Auction_GetAssignmentGroupIndex(u32 a);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(u32 a);
extern void SaveData_SetByteVariable(u32 a, u32 b);
extern void SaveData_SetFlag(u32 a, u32 b);

void WorldMap_ResetAuctionPhaseFlags(void)
{
    u8 *groupFlags;
    s32 n;
    s32 i;
    u8 *auctionSave = Auction_GetSavedState();
    i = 0;
    goto cond;
body:
    groupFlags = auctionSave + 0x6c;
    if (groupFlags[i] & 2) {
        groupFlags[i] &= ~2;
        groupFlags[i] |= 1;
    }
    i++;
cond:
    if (i < 8) goto body;
    SaveData_SetByteVariable(0x1b3, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(2)) == 0) SaveData_SetFlag(0x700, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(5)) == 0) SaveData_SetFlag(0x702, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(9)) == 0) SaveData_SetFlag(0x704, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(0xa)) == 0) SaveData_SetFlag(0x706, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(0x11)) == 0) SaveData_SetFlag(0x708, 0);
    SaveData_SetFlag(0x6e0, 0);
    SaveData_SetFlag(0x6e1, 0);
    SaveData_SetFlag(0x79b, 0);
    SaveData_SetFlag(0x6cc, 0);
    SaveData_SetFlag(0x6cd, 0);
    SaveData_SetFlag(0x6ce, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(2)) == 0) {
        SaveData_SetFlag(0x6da, 0);
        SaveData_SetFlag(0x6db, 0);
    }
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(5)) == 0) SaveData_SetFlag(0x6dd, 0);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(9)) == 0) SaveData_SetFlag(0x6dc, 0);
    n = 0;
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(0xa)) != 0) n++;
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(0x11)) != 0) {
        n++;
    } else {
        SaveData_SetFlag(0x6de, 0);
    }
    if (n != 2) {
        SaveData_SetFlag(0x6df, 0);
        SaveData_SetFlag(0x799, 0);
        SaveData_SetFlag(0x79a, 0);
    }
}
