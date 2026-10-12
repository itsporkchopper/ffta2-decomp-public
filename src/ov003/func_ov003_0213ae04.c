#include "types.h"

typedef struct F { u8 f0 : 1; u8 f1 : 1; u8 rest : 6; } F;
extern u8 *func_020e89a0(void);
extern u32 func_020e89b4(u32 a);
extern s32 func_020e8a70(u32 a);
extern void func_020d0c78(u32 a, u32 b);
extern void func_020d0c20(u32 a, u32 b);

void func_ov003_0213ae04(void)
{
    u8 *f;
    s32 n;
    s32 i;
    u8 *g = func_020e89a0();
    i = 0;
    f = g + 0x6c;
    goto cond;
body:
    if (f[i] & 2) {
        f[i] &= ~2;
        f[i] |= 1;
    }
    i++;
cond:
    if (i < 8) goto body;
    func_020d0c78(0x1b3, 0);
    if (func_020e8a70(func_020e89b4(2)) == 0) func_020d0c20(0x700, 0);
    if (func_020e8a70(func_020e89b4(5)) == 0) func_020d0c20(0x702, 0);
    if (func_020e8a70(func_020e89b4(9)) == 0) func_020d0c20(0x704, 0);
    if (func_020e8a70(func_020e89b4(0xa)) == 0) func_020d0c20(0x706, 0);
    if (func_020e8a70(func_020e89b4(0x11)) == 0) func_020d0c20(0x708, 0);
    func_020d0c20(0x6e0, 0);
    func_020d0c20(0x6e1, 0);
    func_020d0c20(0x79b, 0);
    func_020d0c20(0x6cc, 0);
    func_020d0c20(0x6cd, 0);
    func_020d0c20(0x6ce, 0);
    if (func_020e8a70(func_020e89b4(2)) == 0) {
        func_020d0c20(0x6da, 0);
        func_020d0c20(0x6db, 0);
    }
    if (func_020e8a70(func_020e89b4(5)) == 0) func_020d0c20(0x6dd, 0);
    if (func_020e8a70(func_020e89b4(9)) == 0) func_020d0c20(0x6dc, 0);
    n = 0;
    if (func_020e8a70(func_020e89b4(0xa)) != 0) n++;
    if (func_020e8a70(func_020e89b4(0x11)) != 0) {
        n++;
    } else {
        func_020d0c20(0x6de, 0);
    }
    if (n != 2) {
        func_020d0c20(0x6df, 0);
        func_020d0c20(0x799, 0);
        func_020d0c20(0x79a, 0);
    }
}
