#include "types.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u32 SaveData_GetFlaggedEntryCount(void)
{
    return SaveData_GetMainBlock()->deferredEntryState.flaggedEntryCount;
}
