#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlock(void);
u8 *Unit_GetCompactRecordPool(void) {
    return SaveData_GetSecondaryBlock()->compactUnitRecords;
}
