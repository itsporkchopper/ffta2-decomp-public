#include "save_data.h"

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

u8 UnitList_GetSavedSceneFilterMask(void)
{
    return SaveData_GetSecondaryBlockThunk()->controlFlags.bit14 ? 7 : 3;
}
