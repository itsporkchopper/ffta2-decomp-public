#include "types.h"
extern void (*data_021208c8[])(u32, u32, u32);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
typedef struct { u32 a : 5; u32 c : 1; u32 b : 26; } W;
void func_0200ad24(void) {
    W w;
    vu16 *cnt = (vu16 *)0x4000184;
    for (;;) {
        s32 r;
        u32 irq;
        if (*cnt & 0x4000) {
            *cnt |= 0xc000;
            r = -3;
        } else {
            irq = func_02008b2c();
            if (*cnt & 0x100) {
                func_02008b40(irq);
                r = -4;
            } else {
                *(u32 *)&w = *(vu32 *)0x4100000;
                func_02008b40(irq);
                r = 0;
            }
        }
        if (r == -4) return;
        if (r == -3) continue;
        if (w.a == 0) continue;
        if (data_021208c8[w.a] != 0) {
            data_021208c8[w.a](w.a, w.b, w.c);
            continue;
        }
        if (w.c != 0) continue;
        w.c = 1;
        if (*cnt & 0x4000) {
            *cnt |= 0xc000;
        } else {
            irq = func_02008b2c();
            if (*cnt & 2) {
                func_02008b40(irq);
            } else {
                *(u32 *)(cnt + 2) = *(u32 *)&w;
                func_02008b40(irq);
            }
        }
    }
}
