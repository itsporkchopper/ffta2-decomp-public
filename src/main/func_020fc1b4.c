#include "types.h"
typedef struct { u8 p[3]; u8 f3; } P;
extern P *func_020cbac8(void);
extern u32 func_020b4e18(void *, u32);
u8 func_020fc1b4(s32 a, void *b, u32 c)
{
    P *p;
    if (a == 0) return 0;
    if (c != 4 && c != 5 && c != 6) goto go;
    return 0;
go:
    p = func_020cbac8();
    if (p != 0) {
        u32 v = func_020b4e18(b, 0xe) & 0xff;
        if (v > p->f3) {
            a -= (a * (s32)((v - p->f3) & 0xff)) / 10;
        }
    }
    if (a <= 0) a = 1;
    return a;
}