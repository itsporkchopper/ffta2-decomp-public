#include "types.h"
extern u8 *SaveData_GetSecondaryBlock(void);
u8 *func_020bcab8(void) {
    return SaveData_GetSecondaryBlock() + 0x1264;
}
