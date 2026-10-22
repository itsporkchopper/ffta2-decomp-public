#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 f8;
    u8 pa[0xa];
    u16 f14;
    u8 p16[6];
    u16 f1c;
} B;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 p6[6];
    u16 *fc;
    u16 f10;
    u8 p12[8];
    u16 f1a;
    B *f1c;
} M;

extern s32 func_ov013_0213668c(void);
extern void func_020093e0(void *src, void *dst, u32 n);

void func_ov013_02137cc0(M *m)
{
    B *b;
    u32 n;
    u32 bits;
    u16 *src;
    s32 slot;

    b = m->f1c;
    if (b == 0) {
        return;
    }
    if (m->f2 == 0) {
        switch (m->f4) {
        case 0x15:
            src = m->fc;
            n = m->f10;
            bits = *src;
            slot = func_ov013_0213668c();
            if (n != b->f14) {
                if (n > 0x200) {
                    n = 0x200;
                }
            }
            if (n < 4) {
                return;
            }
            if (!(bits & (1 << slot))) {
                return;
            }
            func_020093e0(src, (u8 *)b + (b->f8 << 9), n);
            *(u16 *)((u8 *)b + b->f8 * 2 + 0x800) = m->f1a >> 1;
            b->f8 = (b->f8 + 1) & 3;
            break;
        case 7:
        case 9:
        case 0x19:
        case 0x1a:
            break;
        }
    } else {
        b->f1c = 5;
    }
}
