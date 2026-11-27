#include "types.h"
extern void func_02113348(void);
extern void func_02113380(void);
s32 EventScript_OpStartCharaMakeAndWait(u8 *self, u8 *cmd) {
    func_02113348();
    *(void **)(self + 0x1c) = (void *)func_02113380;
    return 0x15;
}
