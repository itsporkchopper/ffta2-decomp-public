#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 func_ov013_02134ab0(void);

void func_ov013_02134a78(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        WH_SetError(*(u16 *)(a + 2));
        WH_ChangeSysState(9);
        return;
    }
    if (func_ov013_02134ab0() != 0) return;
    WH_ChangeSysState(9);
}
