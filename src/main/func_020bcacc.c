#include "types.h"
extern u8 *SaveData_GetSecondaryBlock(void);
u8 *func_020bcacc(void) {
    return SaveData_GetSecondaryBlock() + 0x12dc;
}
