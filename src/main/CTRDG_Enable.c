#include "types.h"
extern struct { u32 f0; } gCtrdgAccessEnabled;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern BOOL CTRDG_IsOptionCartridge(void);
extern void OS_SetDPermissionsForProtectionRegion(u32, u32);
void CTRDG_Enable(u32 a) {
    u32 irq = OS_DisableInterrupts();
    gCtrdgAccessEnabled.f0 = a;
    if (CTRDG_IsOptionCartridge() == 0) {
        OS_SetDPermissionsForProtectionRegion(0xf000, a != 0 ? 0x1000 : 0x5000);
    }
    OS_RestoreInterrupts(irq);
}
