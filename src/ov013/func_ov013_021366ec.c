#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *f4;
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern void DC_InvalidateRange(void *p, u32 n);
extern G gWirelessDriverState;

u16 func_ov013_021366ec(void)
{
    u16 r;
    u32 s = OS_DisableInterrupts();
    if (gWirelessDriverState.p == 0) {
        r = 0;
    } else {
        u8 *q = gWirelessDriverState.p->f4;
        DC_InvalidateRange(q + 0x86, 2);
        r = *(u16 *)(q + 0x86);
    }
    OS_RestoreInterrupts(s);
    return r;
}
