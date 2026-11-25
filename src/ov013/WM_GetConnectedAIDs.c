#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    u8 *p;
} G;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern G gWirelessDriverState;

u16 func_ov013_021366bc(void)
{
    u32 s = OS_DisableInterrupts();
    u32 r;
    if (gWirelessDriverState.p != 0) {
        r = *(u32 *)(gWirelessDriverState.p + 0x14c);
    } else {
        r = 0;
    }
    OS_RestoreInterrupts(s);
    return r;
}
