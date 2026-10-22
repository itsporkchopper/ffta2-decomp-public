#include "types.h"
extern u32 func_020ca450(void);
extern u32 func_020ca3f8(u8 *a, u8 *b);
extern s32 func_020ca7b4(u8 *a, u32 b, u32 c, u32 d);
extern void func_020ca4bc(void);
void func_ov007_0213d9bc(u8 *a, u16 *p, u16 *q, u16 v)
{
    u32 f;
    u8 buf[2];

    f = func_020ca450();
    if (a == 0 || (a = *(u8 **)(a + 0xf4)) == 0) return;
    if ((f & 0xc) == 0) return;
    if (func_020ca3f8(buf + 1, buf) == 0) return;
    if (func_020ca7b4(a + 0x84, buf[1], buf[0], 2) < 0) return;
    if ((f & 4) == 0) {
        *q = v;
    } else {
        *p = v;
        *q = *p;
    }
    func_020ca4bc();
}
