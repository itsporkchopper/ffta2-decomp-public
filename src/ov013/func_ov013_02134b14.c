#include "types.h"

extern u16 data_ov013_0213e578;
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02134bd4(void);

typedef struct { u8 p0[2]; u16 f2; u8 p4[4]; u16 f8; u8 pa[6]; u16 f10; } A;

void func_ov013_02134b14(A *a)
{
    u16 m = 1 << a->f10;
    if (a->f2 != 0) {
        WH_SetError(a->f2);
        WH_ChangeSysState(9);
        return;
    }
    switch (a->f8) {
    case 7:
        data_ov013_0213e578 |= m;
        break;
    case 9:
        data_ov013_0213e578 &= ~m;
        break;
    case 0:
        if (func_ov013_02134bd4() != 0) return;
        WH_ChangeSysState(9);
        break;
    case 2:
    case 0x1a:
        break;
    }
}
