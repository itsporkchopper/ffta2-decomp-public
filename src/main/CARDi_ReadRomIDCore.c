#include "types.h"
typedef struct { u8 pad0[0x60]; u32 f60; } C;
extern C *gCardRomHeaderAddress;
extern void CARDi_SetRomOp(u32, u32);
u32 CARDi_ReadRomIDCore(void) {
    u32 v;
    vu32 *ctl = (vu32 *)0x40001a4;
    CARDi_SetRomOp(0xb8000000, 0);
    v = (gCardRomHeaderAddress->f60 & ~0x7000000) | 0xa7000000;
    *ctl = v & -0x2000;
    while ((*ctl & 0x800000) == 0) {
    }
    return *(vu32 *)0x4100010;
}
