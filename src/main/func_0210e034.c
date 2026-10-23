#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u8 pad[0x1c]; u8 *f1c; } G2;
extern G2 data_02132ae0;
extern u8 data_02132d50[];
extern void *func_02030214(u32 a, u32 b);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *a, void *b, u32 n);
extern void func_020835f8(u32 a, u8 *b, void *c, u32 d);
extern void func_020835a4(u32 a, u8 *b, void *c, u32 d);

void func_0210e034(u32 sel, u32 v1, u32 v2)
{
    s32 odd;
    s32 i;
    u8 *buf;
    u32 off;
    s32 n;
    s32 start;
    s32 half;
    u32 q;
    u32 rem;
    u32 *p;
    u32 w;

    switch (sel) {
    case 0: off = 0x2d00; break;
    case 1: off = 0x3100; break;
    case 2: off = 0x3400; break;
    case 3: off = 0x3780; break;
    case 4: off = 0x3880; break;
    case 5: off = 0x3980; break;
    case 6: off = 0x3a80; break;
    case 7: off = 0x3b80; break;
    default: return;
    }
    if (v2 == 0) {
        buf = func_02030214(0x100, 0);
        func_02009594(buf, 0, 0x100);
        func_020835f8(0x23, data_02132ae0.f1c + off, buf, 0x100);
        return;
    }
    if (v1 >= v2) {
        func_020835a4(0x23, data_02132ae0.f1c + off, data_02132d50, 0x100);
        return;
    }
    n = (s32)((v2 - v1) * 0x3e) / (s32)v2 + 1;
    buf = func_02030214(0x100, 0);
    q = (u32)n >> 3;
    rem = n & 7;
    start = 7 - q;
    if (rem == 0) start++;
    func_02009650(data_02132d50, buf, 0x100);
    i = start + 1;
    while (i < 8) {
        func_02009594(buf + i * 0x20, 0, 0x20);
        i++;
    }
    if (q + start == 8) {
        func_02009594(buf + start * 0x20, 0, 0x20);
    } else {
        half = rem >> 1;
        p = (u32 *)(buf + start * 0x20);
        odd = n & 1;
        i = 0;
        while (i < 8) {
            w = p[i];
            if (odd == 0) {
                switch (half) {
                case 1: w &= 0x00ffffff; break;
                case 2: w &= 0xffff; break;
                case 3: w &= 0xff; break;
                case 4: w = 0; break;
                }
            } else {
                switch (half) {
                case 0: w &= 0x0fffffff; break;
                case 1: w &= 0xfffff; break;
                case 2: w &= 0xfff; break;
                case 3: w &= 0xf; break;
                }
            }
            p[i] = w;
            i++;
        }
    }
    func_020835f8(0x23, data_02132ae0.f1c + off, buf, 0x100);
}
