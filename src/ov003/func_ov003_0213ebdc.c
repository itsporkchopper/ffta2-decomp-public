#include "types.h"
extern u8 *gWorldMap;
extern void func_ov003_0213eb88();
extern u32 func_0201db30();
void func_ov003_0213ebdc(u8 a)
{
    gWorldMap[0x8375] = a;
    *(u32 *)(gWorldMap + 0x1b8) = func_0201db30(6, func_ov003_0213eb88, 0x400, 0xa3);
}
