#include "types.h"
extern void func_020a2b30(u32 a);
extern void func_020a2ae8(u32 a);
void func_ov003_02132fc0(u32 a)
{
    if (a & 0x8000) {
        func_020a2b30(a & 0x7fff);
    } else {
        func_020a2ae8(a);
    }
}
