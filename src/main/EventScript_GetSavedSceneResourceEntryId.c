#include "save_data.h"

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

u16 EventScript_GetSavedSceneResourceEntryId(void)
{
    return SaveData_GetSecondaryBlockThunk()->controlFlags.savedSceneResourceEntryId;
}
