#include "save_data.h"

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk();
void MenuWidget_SetEntryResultBonusSelector(u8 entryResultBonusSelector)
{
    SaveData_GetSecondaryBlockThunk()->sceneEntryParameters.entryResultBonusSelector = entryResultBonusSelector;
}
