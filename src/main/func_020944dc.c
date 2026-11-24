#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *func_020bca94(void);
extern u32 func_020b5278();
extern u32 func_020b4e18(u32, u32);
extern void func_020642b0();
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
void func_020944dc(u32 a)
{
    u8 *p;
    u32 h;
    s32 i;
    p = func_020bca94();
    i = 0;
    goto cond;
body:
    h = func_020b5278(p, 0x4a);
    if (!z6(h)) func_020642b0(Battle_GetContext() + 0x1b8 + 0x9c00, h, a);
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
