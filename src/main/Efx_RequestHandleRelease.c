#include "types.h"

extern void func_0202532c(u32 h);
extern void EfxCommon_ReleaseHandle(u32 h);
extern void func_020237f0(u32 h);

void Efx_RequestHandleRelease(u32 h)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        func_0202532c(h);
        break;
    case 2:
        EfxCommon_ReleaseHandle(h);
        break;
    case 3:
        func_020237f0(h);
        break;
    }
}
