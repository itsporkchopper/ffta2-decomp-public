#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *f4;
} P;

extern P *WirelessDriver_GetWork(void);
extern s32 func_ov013_021361cc(void);
extern void DC_InvalidateRange(void *p, u32 n);

u16 func_ov013_021369a0(void)
{
    P *p = WirelessDriver_GetWork();
    if (func_ov013_021361cc() != 0) return 0;
    DC_InvalidateRange(p->f4, 2);
    switch (*(u16 *)p->f4) {
    case 9:
        DC_InvalidateRange(p->f4 + 0x182, 2);
        if (*(u16 *)(p->f4 + 0x182) == 0) return 0;
    case 10:
    case 11:
        DC_InvalidateRange(p->f4 + 0xbc, 2);
        return *(u16 *)(p->f4 + 0xbc);
    default:
        return 0;
    }
}
