#include "types.h"

extern u32 func_0200e3c0(u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 func_0200e414(u32 a)
{
    u32 r;
    u32 s = func_0200e3c0(a, PMi_DummyCallback, &r);
    if (s != 0) {
        return s;
    }
    PMi_WaitBusy();
    return r;
}
