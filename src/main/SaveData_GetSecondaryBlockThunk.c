#include "types.h"
extern u8 *SaveData_GetSecondaryBlock(void);
u8 *SaveData_GetSecondaryBlockThunk(void) {
    return SaveData_GetSecondaryBlock();
}
