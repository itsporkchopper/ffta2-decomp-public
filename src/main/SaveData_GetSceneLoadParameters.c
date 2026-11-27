#include "types.h"
extern u8 *SaveData_GetSecondaryBlockThunk(void);
u8 *SaveData_GetSceneLoadParameters(void) {
    return SaveData_GetSecondaryBlockThunk() + 0x138c;
}
