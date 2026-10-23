#include "types.h"
extern void func_020bcd00(u32 x, u32 y);
extern void func_020bcbdc(u32 m, u32 x, u32 y);
void func_020bccc8(u32 a, u32 x, u32 y) {
    u8 t = a & 0xf;
    func_020bcd00(x, y);
    func_020bcbdc((u8)(t << 3), x, y);
}
