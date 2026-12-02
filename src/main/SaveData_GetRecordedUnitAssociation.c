#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
u8 SaveData_GetRecordedUnitAssociation(u32 associationIndex)
{
    u8 *associations = SaveData_GetSecondaryBlockThunk()->recordedUnitAssociations;

    if (associationIndex >= 0x12) associationIndex = 0x11;
    return associations[associationIndex];
}
