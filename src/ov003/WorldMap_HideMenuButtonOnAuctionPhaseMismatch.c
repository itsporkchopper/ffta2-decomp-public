#include "types.h"
#include "save_data.h"
extern SaveAuctionState *Auction_GetSavedState(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 SaveData_GetCalendarMonth(void);
extern void WorldMap_SetMenuButtonVisible(u32 visible);
u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void)
{
    u32 storedPeriod;
    if (!((u32)(Auction_GetSavedState()->flagBytes[0] << 31) >> 31)) {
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
