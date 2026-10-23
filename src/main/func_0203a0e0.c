#include "types.h"
extern void func_0203a1ec(void *, s32);
void func_0203a0e0(u8 *o, s32 v) {
    u8 n = 0x10;
    s32 i = 0;
    o[3] = n;
    goto cond;
body:
    if (((u8 **)(o + 0x14))[i] != 0) {
        func_0203a1ec(o, *((u8 **)(o + 0x14))[i]);
        ((u8 **)(o + 0x14))[i] = 0;
    }
    i++;
cond:
    if (i < n) goto body;
    o[0] = v;
    o[1] = 0;
    o[2] = 0;
}
