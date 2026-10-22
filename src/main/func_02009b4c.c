#include "types.h"
extern void func_02009d74(u32, u32, u32, u32, u32);
extern void func_0200a558(u32);
void func_02009b4c(u32 a, u32 b, u32 m, u32 d) {
    s32 i;
    u32 t = m;
    for (i = 0; i < 8 && t != 0; i++, t >>= 1) {
        if (t & 1) func_0200a558(i);
    }
    func_02009d74(0xd, a, b, m, d);
}
