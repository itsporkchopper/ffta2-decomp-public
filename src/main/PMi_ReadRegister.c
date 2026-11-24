#include "types.h"

extern u32 PMi_ReadRegisterAsync(u32, u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PMi_ReadRegister(u32 a, u32 b)
{
    u32 r;
    u32 s = PMi_ReadRegisterAsync(a, b, PMi_DummyCallback, &r);
    if (s != 0) {
        return s;
    }
    PMi_WaitBusy();
    return r;
}
