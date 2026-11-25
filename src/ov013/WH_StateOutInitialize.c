#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02136734(void *f);
extern void func_ov013_02135a40(void);

void func_ov013_02135aa4(u8 *a)
{
    s32 r;
    r = *(u16 *)(a + 2);
    if (r != 0) {
        WH_SetError(r);
        WH_ChangeSysState(10);
        return;
    }
    r = func_ov013_02136734(func_ov013_02135a40);
    if (r != 0) {
        WH_SetError(r);
        WH_ChangeSysState(10);
        return;
    }
    WH_ChangeSysState(1);
}
