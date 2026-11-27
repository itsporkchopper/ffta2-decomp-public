#include "types.h"

extern void Rand_Init(void);
extern void SaveData_SetMetadataTextFromMessage(void);
extern void SaveData_InitializeMetadataText(void);
extern void func_020ef3f8(void);
extern void Auction_InitializeAssignedBiddersFromTable(void);
extern void func_020cabcc(void);
extern void func_02106de4(void);

void Setup_InitializeRuntimeDefaults(void)
{
    Rand_Init();
    SaveData_SetMetadataTextFromMessage();
    SaveData_InitializeMetadataText();
    func_020ef3f8();
    Auction_InitializeAssignedBiddersFromTable();
    func_020cabcc();
    func_02106de4();
}
