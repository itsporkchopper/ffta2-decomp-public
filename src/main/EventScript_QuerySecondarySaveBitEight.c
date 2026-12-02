#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
u32 EventScript_QuerySecondarySaveBitEight(void)
{
    return SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded;
}
