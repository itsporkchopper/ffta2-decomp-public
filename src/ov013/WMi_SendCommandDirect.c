#include "types.h"

extern u16 *func_ov013_02136048(void);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern s32 PXI_SendWordByFifo(s32 a, void *b, s32 c);
extern void OS_SendMessage(void *a, void *b, s32 c);
extern u8 data_ov013_0213f5c8[];

s32 func_ov013_0213614c(void *src, u32 n)
{
    u16 *p;
    s32 r;
    p = func_ov013_02136048();
    if (p == 0) return 8;
    MI_CpuCopy8(src, p, n);
    DC_StoreRange(p, n);
    r = PXI_SendWordByFifo(10, p, 0);
    OS_SendMessage(data_ov013_0213f5c8, p, 1);
    if (r < 0) return 8;
    return 2;
}
