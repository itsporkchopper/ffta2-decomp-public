#include "types.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
void MenuWidget_ClearStateFourEntryResultFlag(void)
{
    SaveData_GetMainBlock()->deferredEntryState.stateFourEntryResultPending = 0;
}
