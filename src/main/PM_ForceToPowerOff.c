#include "types.h"

extern u32 func_0200e4e0(void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PM_ForceToPowerOff(void)
{
    u32 r;
    u32 s = func_0200e4e0(PMi_DummyCallback, &r);
    if (s != 0) {
        return s;
    }
    PMi_WaitBusy();
    return r;
}
