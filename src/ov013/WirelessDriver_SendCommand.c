#include "types.h"

typedef char *va_list;
#define va_start(ap, p) ((ap) = (va_list)(((u32)&(p)) & ~3) + 4)
#define va_arg(ap, t) (*(t *)(((ap) += 4) - 4))

extern u16 *func_ov013_02136048(void);
extern void DC_StoreRange(void *p, u32 n);
extern s32 PXI_SendWordByFifo(s32 a, void *b, s32 c);
extern void OS_SendMessage(void *a, void *b, s32 c);
extern u8 data_ov013_0213f5c8[];

#pragma opt_lifetimes off
s32 WirelessDriver_SendCommand(u16 id, u16 n, ...)
{
    va_list ap; u16 *p; s32 i; s32 r;
    if ((p = func_ov013_02136048()) == 0) return 8;
    p[0] = id;
    va_start(ap, n);
    for (i = 0; i < n; i++) ((u32 *)p)[i + 1] = va_arg(ap, u32);
    DC_StoreRange(p, 0x100);
    r = PXI_SendWordByFifo(10, p, 0);
    OS_SendMessage(data_ov013_0213f5c8, p, 1);
    if (r < 0) return 8;
    return 2;
}
