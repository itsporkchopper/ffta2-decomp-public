#include "types.h"
void func_02010a58(u32 *in) {
    u16 *p = (u16 *)0x4000204;
    *p = (in[0] << 2) | (*p & ~0xc);
    *p = (in[1] << 4) | (*p & ~0x10);
}