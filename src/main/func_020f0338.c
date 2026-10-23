#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
extern void func_ov000_01fff130(V4 *, void *, u32);
extern void func_ov000_01ffe94c(void *, void *);
extern void func_ov000_01ffd224(u32);
extern void func_ov000_01ffd29c(void *, void *);
extern s32 func_ov000_01ffed38(void *, u32);
extern void func_0202fc14(u32, void *);
#define S16(o) (*(s16 *)(a + (o)))
void func_020f0338(u8 *a)
{
    u8 *g = *(u8 **)(a + 0x10);
    V4 t;
    s32 i;
    func_ov000_01fff130(&t, g + 0x50, *(u32 *)(a + 0x28));
    *(V4 *)(a + 0x1f8) = t;
    func_ov000_01ffe94c(a + 0x1f8, a + 0x40);
    if (*(u32 *)(a + 8) != 0) {
        func_ov000_01ffd224(*(u32 *)(a + 8));
        func_ov000_01ffd29c(a + 0x1f8, a + 0x1f8);
    }
    *(V4 *)(a + 0x60) = *(V4 *)(a + 0x50);
    *(V4 *)(a + 0x50) = *(V4 *)(a + 0x1f8);
    for (i = 0x7f; i > 0; i--) {
        S16(0x228 + i * 2) = S16(0x228 + i * 2 - 2);
        S16(0x328 + i * 2) = S16(0x328 + i * 2 - 2);
    }
    S16(0x228) = (s16)(*(s32 *)(a + 0x1f8) * 100 / 4096) << 5;
    S16(0x328) = (s16)(*(s32 *)(a + 0x1fc) * 100 / 4096) << 5;
    S16(0x428) = S16(0x228);
    S16(0x468) = S16(0x328);
    for (i = 1; i < g[0x2b8]; i++) {
        s32 m = i * g[0x2b9];
        if (m >= 0x80) {
            S16(0x428 + i * 2) = S16(0x326);
            S16(0x468 + i * 2) = S16(0x426);
        } else {
            S16(0x428 + i * 2) = S16(0x228 + m * 2);
            S16(0x468 + i * 2) = S16(0x328 + m * 2);
        }
    }
    *(s32 *)(a + 0x20c) = func_ov000_01ffed38(g + 0xc8, *(u32 *)(a + 0x28));
    for (i = 0; i < 3; i++) {
        S16(0x210 + i * 2 + 0x200 - 0x200) = func_ov000_01ffed38(g + 0xd8 + i * 16, *(u32 *)(a + 0x28)) << 5;
    }
    func_0202fc14(2, a);
}
