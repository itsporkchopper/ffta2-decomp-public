#include "types.h"
typedef struct { u8 pad[0x9c]; u8 auctionPhaseBit : 1; } WorldMapAuctionPhaseAccess;
extern WorldMapAuctionPhaseAccess *Auction_GetSavedState(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 SaveData_GetCalendarMonth(void);
extern void WorldMap_SetMenuButtonVisible(u32 a);
u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void)
{
    u32 storedPeriod;
    if (!Auction_GetSavedState()->auctionPhaseBit) {
        storedPeriod = SaveData_GetByteVariable(0xc3);
        if (storedPeriod == SaveData_GetCalendarMonth()) {
            WorldMap_SetMenuButtonVisible(0);
            return 1;
        }
    } else {
        storedPeriod = SaveData_GetByteVariable(0xc3);
        if (storedPeriod != SaveData_GetCalendarMonth()) {
            WorldMap_SetMenuButtonVisible(0);
            return 1;
        }
    }
    return 0;
}
