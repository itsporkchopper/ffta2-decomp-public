#include "types.h"

extern u32 PMi_ReadRegister(u32, u16 *);

u32 PM_GetBackLight(u32 *p, u32 *q)
{
    u16 v;
    u32 r = PMi_ReadRegister(0, &v);
    if (r != 0) {
        return r;
    }
    if (p != 0) {
        *p = (v & 8) != 0;
    }
    if (q != 0) {
        *q = (v & 4) != 0;
    }
    return r;
}
