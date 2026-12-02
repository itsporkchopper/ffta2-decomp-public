#include "types.h"

extern u32 PMi_ReadRegisterAsync(u32, u32, void *, u32 *);
extern void PMi_DummyCallback(u32, u32 *);
extern void PMi_WaitBusy(void);

u32 PMi_ReadRegister(u32 registerIndex, u32 valueOut)
{
    u32 value;
    u32 status = PMi_ReadRegisterAsync(registerIndex, valueOut, PMi_DummyCallback, &value);
    if (status != 0) {
        return status;
    }
    PMi_WaitBusy();
    return value;
}
