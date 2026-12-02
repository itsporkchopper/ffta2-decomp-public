#include "types.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u32 MenuWidget_GetPendingEntryResultValuesFlag(void)
{
    return SaveData_GetMainBlock()->deferredEntryState.entryResultValuesPending;
}
