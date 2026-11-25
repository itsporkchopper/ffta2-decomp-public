#include "types.h"

typedef struct {
    u8 pad[0xc8];
    void *fc8;
} P;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern s32 WMi_CheckInitialized(void);
extern P *WMi_GetSystemWork(void);

s32 WM_SetIndCallback(void *f)
{
    u32 s = OS_DisableInterrupts();
    s32 r = WMi_CheckInitialized();
    if (r != 0) {
        OS_RestoreInterrupts(s);
        return r;
    }
    WMi_GetSystemWork()->fc8 = f;
    OS_RestoreInterrupts(s);
    return 0;
}
