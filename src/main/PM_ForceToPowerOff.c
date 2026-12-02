#include "types.h"

extern u32 PM_ForceToPowerOffAsync(void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PM_ForceToPowerOff(void)
{
    u32 result;
    u32 status = PM_ForceToPowerOffAsync(PMi_DummyCallback, &result);
    if (status != 0) {
        return status;
    }
    PMi_WaitBusy();
    return result;
}
