#include "types.h"
extern u32 func_020b4e18(u32, u32);
extern void func_0206eb8c();
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (func_020b4e18(a, 8) & m) != 0; }
void func_02094ab8(u32 a)
{
    s32 n;
    if (z6(a)) return;
    n = 0;
    if (m8(a, 0x20)) {
        if (m8(a, 0x80)) n = 1;
    }
    if (n) return;
    func_0206eb8c(a);
}
