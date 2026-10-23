#include "types.h"

extern u32 func_0203edf8(void *a, u8 *b, u32 *out);
extern void func_02009650(u32 a, u32 b, u32 c);
extern void func_0203dc10(u8 *b);

void func_02040580(void *a, u8 *b, u32 c, s32 d)
{
    u32 out;
    *(u32 *)(b + 0x14c) = c;
    if (d != 0) {
        u32 r = func_0203edf8(a, b, &out);
        func_02009650(out, c, r);
    } else if (*(u32 *)(b + 0x50) != 0) {
        func_0203edf8(a, b, &out);
        *(u32 *)(b + 0x50) = out;
    }
    func_0203dc10(b);
}
