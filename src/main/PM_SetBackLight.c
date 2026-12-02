#include "types.h"

extern u32 PM_SetBackLightAsync(u32, u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PM_SetBackLight(u32 lightIndex, u32 enable)
{
    u32 result;
    u32 status = PM_SetBackLightAsync(lightIndex, enable, PMi_DummyCallback, &result);
    if (status != 0) {
        return status;
    }
    PMi_WaitBusy();
    return result;
}
