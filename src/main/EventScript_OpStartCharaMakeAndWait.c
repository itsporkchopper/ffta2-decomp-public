#include "types.h"
extern void CharaMake_StartTaskIfAbsent(void);
extern void func_02113380(void);
s32 EventScript_OpStartCharaMakeAndWait(u8 *self, u8 *cmd) {
    CharaMake_StartTaskIfAbsent();
    *(void **)(self + 0x1c) = (void *)func_02113380;
    return 0x15;
}
