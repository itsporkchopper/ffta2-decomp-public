#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    u32 p;
} G;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern s32 WMi_CheckInitialized(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void func_ov013_02136670(void);
extern void PXI_SetFifoRecvCallback(s32 a, s32 b);
extern G gWirelessDriverState;

s32 WM_Finish(void)
{
    u32 s = OS_DisableInterrupts();
    s32 r;
    if (WMi_CheckInitialized() != 0) {
        OS_RestoreInterrupts(s);
        return 3;
    }
    r = WMi_CheckStateEx(1, 0);
    if (r != 0) return r;
    func_ov013_02136670();
    PXI_SetFifoRecvCallback(10, 0);
    gWirelessDriverState.p = 0;
    gWirelessDriverState.flag = 0;
    OS_RestoreInterrupts(s);
    return 0;
}
