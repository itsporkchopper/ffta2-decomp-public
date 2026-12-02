#include "types.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
void MenuWidget_ClearEntryGroupResultProcessingPendingFlag(void)
{
    SaveData_GetMainBlock()->deferredEntryState.entryGroupResultProcessingPending = 0;
}
