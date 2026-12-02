#include "types.h"

typedef struct {
    u8 pad[0xc8];
    void *indicationCallback;
} WmSystemWorkView;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern s32 WMi_CheckInitialized(void);
extern WmSystemWorkView *WMi_GetSystemWork(void);

s32 WM_SetIndCallback(void *indicationCallback)
{
    u32 irq = OS_DisableInterrupts();
    s32 result = WMi_CheckInitialized();
    if (result != 0) {
        OS_RestoreInterrupts(irq);
        return result;
    }
    WMi_GetSystemWork()->indicationCallback = indicationCallback;
    OS_RestoreInterrupts(irq);
    return 0;
}
