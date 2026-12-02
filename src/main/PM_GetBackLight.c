#include "types.h"

extern u32 PMi_ReadRegister(u32, u16 *);

u32 PM_GetBackLight(u32 *light0Enabled, u32 *light1Enabled)
{
    u16 registerValue;
    u32 result = PMi_ReadRegister(0, &registerValue);
    if (result != 0) {
        return result;
    }
    if (light0Enabled != 0) {
        *light0Enabled = (registerValue & 8) != 0;
    }
    if (light1Enabled != 0) {
        *light1Enabled = (registerValue & 4) != 0;
    }
    return result;
}
