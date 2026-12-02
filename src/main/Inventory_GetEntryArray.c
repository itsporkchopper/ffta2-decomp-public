#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u8 *Inventory_GetEntryArray(void)
{
    return (u8 *)SaveData_GetMainBlock()->inventory;
}
