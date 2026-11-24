#include "types.h"

typedef struct {
    u16 flag;
    u16 pad;
    u32 p;
} G;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern s32 func_ov013_021361cc(void);
extern s32 func_ov013_02136230(s32 a, s32 b);
extern void func_ov013_02136670(void);
extern void PXI_SetFifoRecvCallback(s32 a, s32 b);
extern G data_ov013_0213f5c0;

s32 func_ov013_02135fc0(void)
{
    u32 s = OS_DisableInterrupts();
    s32 r;
    if (func_ov013_021361cc() != 0) {
        OS_RestoreInterrupts(s);
        return 3;
    }
    r = func_ov013_02136230(1, 0);
    if (r != 0) return r;
    func_ov013_02136670();
    PXI_SetFifoRecvCallback(10, 0);
    data_ov013_0213f5c0.p = 0;
    data_ov013_0213f5c0.flag = 0;
    OS_RestoreInterrupts(s);
    return 0;
}
