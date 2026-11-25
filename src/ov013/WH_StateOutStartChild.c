#include "types.h"

extern u16 data_ov013_0213e57a;
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_021352e0(void);

typedef struct { u8 p0[2]; u16 f2; u8 p4[4]; u16 f8; u16 fa; } A;

void func_ov013_021351fc(A *a)
{
    if (a->f2 != 0) {
        WH_SetError(a->f2);
        if (a->f2 == 0xc) {
            WH_ChangeSysState(9);
        } else if (a->f2 == 0xb) {
            WH_ChangeSysState(9);
        } else if (a->f2 == 1) {
            WH_ChangeSysState(8);
        } else {
            WH_ChangeSysState(9);
        }
        return;
    }
    if (a->f8 == 8) return;
    if (a->f8 == 7) {
        WH_ChangeSysState(4);
        if (func_ov013_021352e0() == 0) {
            WH_ChangeSysState(3);
            return;
        }
        data_ov013_0213e57a = a->fa;
        return;
    }
    if (a->f8 == 6) return;
    if (a->f8 == 9) {
        WH_SetError(0x14);
        WH_ChangeSysState(9);
        return;
    }
    if (a->f8 == 0x1a) return;
    WH_ChangeSysState(9);
}
