#include "types.h"

extern u32 PMi_SetLEDAsync(u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PMi_SetLED(u32 a)
{
    u32 r;
    u32 s = PMi_SetLEDAsync(a, PMi_DummyCallback, &r);
    if (s != 0) {
        return s;
    }
    PMi_WaitBusy();
    return r;
}
