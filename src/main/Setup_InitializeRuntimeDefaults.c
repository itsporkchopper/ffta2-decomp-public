#include "types.h"

extern void Rand_Init(void);
extern void SaveData_SetMetadataTextFromMessage(void);
extern void SaveData_InitializeMetadataText(void);
extern void SaveData_InitializeCalendarDayIndex(void);
extern void Auction_InitializeAssignedBiddersFromTable(void);
extern void WorldMap_InitializeAreaRouteNodeFlags(void);
extern void ItemMenu_InitializeItemListingFlags(void);

void Setup_InitializeRuntimeDefaults(void)
{
    Rand_Init();
    SaveData_SetMetadataTextFromMessage();
    SaveData_InitializeMetadataText();
    SaveData_InitializeCalendarDayIndex();
    Auction_InitializeAssignedBiddersFromTable();
    WorldMap_InitializeAreaRouteNodeFlags();
    ItemMenu_InitializeItemListingFlags();
}
