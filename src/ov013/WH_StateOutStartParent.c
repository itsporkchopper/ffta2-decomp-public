#include "types.h"

extern u16 gWhConnectBitmap;
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WH_StateInStartParentMP(void);

typedef struct { u8 p0[2]; u16 f2; u8 p4[4]; u16 f8; u8 pa[6]; u16 f10; } A;

void WH_StateOutStartParent(A *a)
{
    u16 m = 1 << a->f10;
    if (a->f2 != 0) {
        WH_SetError(a->f2);
        WH_ChangeSysState(9);
        return;
    }
    switch (a->f8) {
    case 7:
        gWhConnectBitmap |= m;
        break;
    case 9:
        gWhConnectBitmap &= ~m;
        break;
    case 0:
        if (WH_StateInStartParentMP() != 0) return;
        WH_ChangeSysState(9);
        break;
    case 2:
    case 0x1a:
        break;
    }
}
