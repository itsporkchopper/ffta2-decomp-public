#include "types.h"
void func_02010a58(u32 *in) {
    u16 *p = (u16 *)0x4000204;
    *p = (*p & ~0xc) | (in[0] << 2);
    *p = (*p & ~0x10) | (in[1] << 4);
}
