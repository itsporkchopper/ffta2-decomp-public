#include "types.h"

extern u32 PMi_SetLEDAsync(u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PMi_SetLED(u32 ledPattern)
{
    u32 result;
    u32 status = PMi_SetLEDAsync(ledPattern, PMi_DummyCallback, &result);
    if (status != 0) {
        return status;
    }
    PMi_WaitBusy();
    return result;
}
