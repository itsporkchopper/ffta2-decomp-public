#include "types.h"

extern void Rand_Init(void);
extern void SaveData_SetMetadataTextFromMessage(void);
extern void SaveData_InitializeMetadataText(void);
extern void func_020ef3f8(void);
extern void Auction_InitializeAssignedBiddersFromTable(void);
extern void func_020cabcc(void);
extern void ItemMenu_InitializeItemListingFlags(void);

void Setup_InitializeRuntimeDefaults(void)
{
    Rand_Init();
    SaveData_SetMetadataTextFromMessage();
    SaveData_InitializeMetadataText();
    func_020ef3f8();
    Auction_InitializeAssignedBiddersFromTable();
    func_020cabcc();
    ItemMenu_InitializeItemListingFlags();
}
