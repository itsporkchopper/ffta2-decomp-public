#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18;
} T;

extern T data_02120a0c;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 func_0200e008(void)
{
    u32 s = OS_DisableInterrupts();
    if (data_02120a0c.f18 != 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    data_02120a0c.f18 = 1;
    OS_RestoreInterrupts(s);
    return 1;
}
