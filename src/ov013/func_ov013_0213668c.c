#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    u8 *p;
} G;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern G data_ov013_0213f5c0;

u16 func_ov013_0213668c(void)
{
    u32 s = OS_DisableInterrupts();
    u16 r;
    if (data_ov013_0213f5c0.p != 0) {
        r = *(u16 *)(data_ov013_0213f5c0.p + 0x150);
    } else {
        r = 0;
    }
    OS_RestoreInterrupts(s);
    return r;
}
