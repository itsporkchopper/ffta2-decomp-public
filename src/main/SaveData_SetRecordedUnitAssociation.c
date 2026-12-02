#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
void SaveData_SetRecordedUnitAssociation(u32 associationIndex, u8 associationValue)
{
    u8 *associations = SaveData_GetSecondaryBlockThunk()->recordedUnitAssociations;

    if (associationIndex >= 0x12) associationIndex = 0x11;
    associations[associationIndex] = associationValue;
}
