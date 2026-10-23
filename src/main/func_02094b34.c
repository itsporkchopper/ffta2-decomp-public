#include "types.h"
extern u8 *func_020bca94(void);
extern u32 func_020b5278();
extern u32 func_020b4e18(u32, u32);
extern void func_0206eb8c();
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (func_020b4e18(a, 8) & m) != 0; }
void func_02094b34(void)
{
    u8 *p;
    u32 h;
    s32 i;
    s32 n;
    p = func_020bca94();
    i = 0;
    goto cond;
body:
    h = func_020b5278(p, 0x4a);
    if (!z6(h)) {
        n = 0;
        if (m8(h, 0x20)) {
            if (m8(h, 0x80)) n = 1;
        }
        if (!n) func_0206eb8c(h);
    }
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
