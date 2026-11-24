#include "types.h"

extern u32 PM_ForceToPowerOffAsync(void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PM_ForceToPowerOff(void)
{
    u32 r;
    u32 s = PM_ForceToPowerOffAsync(PMi_DummyCallback, &r);
    if (s != 0) {
        return s;
    }
    PMi_WaitBusy();
    return r;
}
