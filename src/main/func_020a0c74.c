#include "types.h"
extern u32 SaveData_GetMetadata(void);
u32 func_020a0c74(void) {
    return SaveData_GetMetadata() + 4;
}
