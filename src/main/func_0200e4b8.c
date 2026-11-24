#include "types.h"

extern u32 func_0200e43c(u32, u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 func_0200e4b8(u32 a, u32 b)
{
    u32 r;
    u32 s = func_0200e43c(a, b, PMi_DummyCallback, &r);
    if (s != 0) {
        return s;
    }
    PMi_WaitBusy();
    return r;
}
