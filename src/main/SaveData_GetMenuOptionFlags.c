#include "types.h"
extern u32 SaveData_GetMetadata(void);
u32 SaveData_GetMenuOptionFlags(void) {
    return SaveData_GetMetadata() + 4;
}
