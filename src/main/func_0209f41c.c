#include "types.h"
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32 a);
extern void func_02099068(void);
s32 func_0209f41c(u8 *self, u8 *cmd) {
    UiWindow_GetOrCreateNumericWindowWithDefaults(cmd[2]);
    *(void **)(self + 0x1c) = (void *)func_02099068;
    return 0x15;
}
