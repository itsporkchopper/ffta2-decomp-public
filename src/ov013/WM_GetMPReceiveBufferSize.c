#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *f4;
} P;

extern P *WirelessDriver_GetWork(void);
extern s32 WirelessDriver_CheckAllowedStates(s32 n, ...);
extern void DC_InvalidateRange(void *p, u32 n);

u32 func_ov013_021368bc(void)
{
    P *p = WirelessDriver_GetWork();
    u32 n;
    s32 fl;
    if (WirelessDriver_CheckAllowedStates(2, 7, 8) != 0) return 0;
    DC_InvalidateRange(p->f4 + 0xc, 4);
    if (*(u32 *)(p->f4 + 0xc) == 1) return 0;
    DC_InvalidateRange(p->f4 + 0x188, 2);
    fl = (*(u16 *)(p->f4 + 0x188) == 0);
    DC_InvalidateRange(p->f4 + 0x3e, 2);
    n = *(u16 *)(p->f4 + 0x3e);
    if (fl == 1) {
        DC_InvalidateRange(p->f4 + 0xf8, 2);
        return (((n + 0xc) * *(u16 *)(p->f4 + 0xf8) + 0x29) & ~0x1f) << 1;
    }
    return ((n + 0x51) & ~0x1f) << 1;
}
