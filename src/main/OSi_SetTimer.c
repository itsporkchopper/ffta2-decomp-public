#include "types.h"
typedef struct { u32 pad[3]; u64 fire; } A;
extern u64 OS_GetTick(void);
extern void func_020066c4(u32, void *, u32);
extern void OS_EnableIrqMask(u32);
extern void func_020089d0(void);
void OSi_SetTimer(A *a) {
    s64 d;
    u16 v;
    u64 now = OS_GetTick();
    *(vu16 *)0x04000106 = 0;
    d = a->fire - now;
    func_020066c4(1, func_020089d0, 0);
    if (d < 0) {
        v = 0xfffe;
    } else if (d < 0x10000) {
        v = ~d;
    } else {
        v = 0;
    }
    *(vu16 *)0x04000104 = v;
    *(vu16 *)0x04000106 = 0xc1;
    OS_EnableIrqMask(0x10);
}
