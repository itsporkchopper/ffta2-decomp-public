#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
u8 *SaveData_GetTileFlagGridState(void) {
    return SaveData_GetSecondaryBlockThunk() + 0x13c4;
}
