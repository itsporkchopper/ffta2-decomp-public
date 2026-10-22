#include "types.h"

extern u32 func_0201c364(u32 a);
extern u32 func_0201c5dc(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 func_0201c38c(u32 a, u32 b, u32 c, u32 d);
extern void func_02007b60(u32 a, u32 b);

u32 func_0201c934(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u32 r5 = func_0201c364(a);
    u32 r4;
    if (r5 == 0) {
        return 0;
    }
    if (e == 0) {
        return 0;
    }
    r4 = func_0201c5dc(e, r5 + 0x20, b, c, d);
    if (r4 == 0) {
        return 0;
    }
    if (r5 != func_0201c38c(a, r4, r5, 0)) {
        return 0;
    }
    func_02007b60(r4, r5);
    return r4;
}
