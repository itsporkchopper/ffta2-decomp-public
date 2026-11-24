#include "types.h"
extern struct { u32 f0; } data_02121388;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern BOOL func_02010834(void);
extern void OS_SetDPermissionsForProtectionRegion(u32, u32);
void func_02010b5c(u32 a) {
    u32 irq = OS_DisableInterrupts();
    data_02121388.f0 = a;
    if (func_02010834() == 0) {
        OS_SetDPermissionsForProtectionRegion(0xf000, a != 0 ? 0x1000 : 0x5000);
    }
    OS_RestoreInterrupts(irq);
}
