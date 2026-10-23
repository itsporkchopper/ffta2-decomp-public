#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211c5b0[];
extern s32 func_02096b14(void);
extern void func_02096bec(s32, u8 *, u8 *);
s32 func_0206a1bc(S *s)
{
    s32 n;
    s32 *p1;
    s32 *p2;
    u8 b1, b0;
    s32 r;
    func_01ff9218(s, data_0211c5b0, &n, &p1, &p2);
    if (func_02096b14() <= n) {
        r = 0;
    } else {
        func_02096bec(n, &b1, &b0);
        *p1 = b1;
        r = 1;
        *p2 = b0;
    }
    s->f208 = r;
    return 2;
}
