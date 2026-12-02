#include "save_data.h"

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk();
u8 MenuWidget_GetEntryResultBonusSelector(void)
{
    return SaveData_GetSecondaryBlockThunk()->sceneEntryParameters.entryResultBonusSelector;
}
