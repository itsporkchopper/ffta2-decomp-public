#include "types.h"
extern u8 *func_020bca94(void);
extern u32 func_020b5278();
extern u32 func_020b4e18(u32, u32);
extern void func_0206dd28();
extern void func_0206d858();
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
void func_02094ca0(s32 a, s32 b)
{
    u8 *p;
    u32 h;
    s32 i;
    p = func_020bca94();
    i = 0;
    goto cond;
body:
    h = func_020b5278(p, 0x4a);
    if (!z6(h)) {
        if (b != 0) {
            func_0206dd28(h, a != 0 ? 0x1f : 0);
            if (a != 0) p[0x1a] &= ~2; else p[0x1a] |= 2;
        } else {
            func_0206d858(h, a != 0 ? 0x1f : 0);
            if (a != 0) p[0x1a] &= ~1; else p[0x1a] |= 1;
        }
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
