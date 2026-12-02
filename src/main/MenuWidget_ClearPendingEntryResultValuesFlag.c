#include "types.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
void MenuWidget_ClearPendingEntryResultValuesFlag(void)
{
    SaveData_GetMainBlock()->deferredEntryState.entryResultValuesPending = 0;
}
