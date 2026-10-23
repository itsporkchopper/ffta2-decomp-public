#include "types.h"
extern void func_020835f8(u32, u32, u32, u32);
extern void func_020835a4(u32, u32, u32, u32);
void func_020a1670(u32 a, u32 b, u32 c, u32 d) {
    if (d != 0) {
        func_020835f8(0, b, a, c);
    } else {
        func_020835a4(0, b, a, c);
    }
}
