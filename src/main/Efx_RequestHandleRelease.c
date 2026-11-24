#include "types.h"

extern void func_0202532c(u32 h);
extern void EfxCommon_ReleaseHandle(u32 h);
extern void func_020237f0(u32 h);

void Efx_RequestHandleRelease(u32 handle)
{
    switch ((handle >> 28) & 0xf) {
    case 1:
        func_0202532c(handle);
        break;
    case 2:
        EfxCommon_ReleaseHandle(handle);
        break;
    case 3:
        func_020237f0(handle);
        break;
    }
}
