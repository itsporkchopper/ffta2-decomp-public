#include "save_data.h"

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

void EventScript_SetSavedSceneResourceEntryId(u16 entryId)
{
    SaveData_GetSecondaryBlockThunk()->controlFlags.savedSceneResourceEntryId = entryId;
}
