#include "types.h"
typedef struct { u8 p0[8]; s32 f8; s32 fc; s32 f10; u8 p1[0x14]; s32 f2c; } Q;
typedef struct { u8 p[0x6ac]; u32 f6ac; u8 p1[8]; u32 f6b8; } G;
extern void func_0201f188(s32);
extern u32 func_020415ec(u32, void *);
extern Q *func_02041624(u32, u32);
extern void func_020a18a4();
void func_020ee5f0(G *g, u8 *q)
{
    Q *r;
    func_0201f188(*(s32 *)(q + 0x10));
    *(s32 *)(q + 0x10) = 0;
    if (*(s32 *)(q + 0xc) >= 2 && g->f6b8 != 0) {
        r = func_02041624(g->f6b8, q[0x29]);
        if (r != 0) {
            r->f8 = r->f8 - 1;
            if (r->f8 <= 0) {
                r->f8 = 0;
                g->f6b8 = func_020415ec(g->f6b8, r);
                func_020a18a4(8, (u8 *)r + 0x10, 0);
            }
        }
    }
    g->f6ac = func_020415ec(g->f6ac, q);
    if (*(s32 *)(q + 0x2c) == -1) return;
    func_020a18a4(9, q + 0x2c);
}
