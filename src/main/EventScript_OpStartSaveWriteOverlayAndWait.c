#include "types.h"
extern void func_0209c25c(void);
extern void func_0209c268(void);
s32 EventScript_OpStartSaveWriteOverlayAndWait(u8 *self, u8 *cmd) {
    func_0209c25c();
    *(void **)(self + 0x1c) = (void *)func_0209c268;
    return 0x15;
}
