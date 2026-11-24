#include "types.h"
extern struct { u16 *p; s32 a; s32 b; } data_0212eea8;
extern s32 Map_IsInitialized(void);
extern s32 func_0208afdc(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void func_0208c048(void);
void func_0208efdc(void)
{
    void *m;
    if (Map_IsInitialized() != 0) return;
    if (func_0208afdc() != 0) return;
    m = Mem_AllocFromHeap(6, 0x1e8, 5, 1);
    MI_CpuFill8(m, 0, 0x1e8);
    data_0212eea8.p = m;
    func_0208c048();
    if (data_0212eea8.a != 0) *data_0212eea8.p = 2;
}
