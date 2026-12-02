#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u32 Auction_GetSavedState(void)
{
    return (u32)&SaveData_GetMainBlock()->auction;
}
