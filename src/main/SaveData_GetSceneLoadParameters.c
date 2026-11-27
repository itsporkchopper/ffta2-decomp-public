#include "types.h"
extern u8 *func_020bca7c(void);
u8 *SaveData_GetSceneLoadParameters(void) {
    return func_020bca7c() + 0x138c;
}
