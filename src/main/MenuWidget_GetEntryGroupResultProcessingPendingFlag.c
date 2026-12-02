#include "types.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u32 MenuWidget_GetEntryGroupResultProcessingPendingFlag(void)
{
    return SaveData_GetMainBlock()->deferredEntryState.entryGroupResultProcessingPending;
}
