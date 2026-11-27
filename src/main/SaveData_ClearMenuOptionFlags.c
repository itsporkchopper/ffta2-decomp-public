#include "types.h"
extern u32 *SaveData_GetMenuOptionFlags(void);
void SaveData_ClearMenuOptionFlags(void) {
    SaveData_GetMenuOptionFlags();
    *SaveData_GetMenuOptionFlags() &= ~1;
    *SaveData_GetMenuOptionFlags() &= ~2;
    *SaveData_GetMenuOptionFlags() &= ~4;
    *SaveData_GetMenuOptionFlags() &= ~0x10;
}
