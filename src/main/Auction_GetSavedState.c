#include "types.h"
extern u32 SaveData_GetMainBlock(void);
u32 Auction_GetSavedState(void)
{
    return SaveData_GetMainBlock() + 0x1ec + 0x2800;
}
