#include "types.h"
extern u8 *SaveData_GetSecondaryBlock(void);
u8 *Unit_GetAuxiliaryFullRecordPool(void) {
    return SaveData_GetSecondaryBlock() + 0x514;
}
