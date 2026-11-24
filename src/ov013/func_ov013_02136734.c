#include "types.h"

typedef struct {
    u8 pad[0xc8];
    void *fc8;
} P;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern s32 func_ov013_021361cc(void);
extern P *WirelessDriver_GetWork(void);

s32 func_ov013_02136734(void *f)
{
    u32 s = OS_DisableInterrupts();
    s32 r = func_ov013_021361cc();
    if (r != 0) {
        OS_RestoreInterrupts(s);
        return r;
    }
    WirelessDriver_GetWork()->fc8 = f;
    OS_RestoreInterrupts(s);
    return 0;
}
