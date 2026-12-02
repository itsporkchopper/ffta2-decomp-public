#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;

extern u32 SaveData_GetByteVariable(s32 variableIndex);
extern s32 Auction_GetEffectiveAssignmentCode(u32 areaId);

BOOL ItemMenu_IsAuctionPriceAdjustmentActive(void)
{
    return Auction_GetEffectiveAssignmentCode(SaveData_GetByteVariable(0x16)) == 0x20;
}
