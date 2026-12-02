#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlock(void);
u8 *Unit_GetAuxiliaryFullRecordPool(void) {
    return (u8 *)SaveData_GetSecondaryBlock()->auxiliaryUnits;
}
