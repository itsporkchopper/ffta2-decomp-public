#include "types.h"

typedef struct Fl { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; } Fl;

extern u16 func_0201ead8(void);
extern u16 func_0201eae8(void);
extern u32 func_0201eac8(void);
extern u32 func_020ca450(void);
extern u32 func_020e0cc0(u32 a);
extern BOOL func_020ca3f8(u8 *a, u8 *b);
extern BOOL func_020ca90c(u32 a, u32 b, u32 c);
extern s32 _s32_div_f(s32 a, s32 b);
extern void func_020b472c(u8 *a, u32 b, u32 c, u32 d, u32 e);

void func_ov007_0213fb80(u8 *p)
{
    u16 k4;
    u16 k5;
    u32 v;
    u32 t;
    u8 *q;
    u32 r9;
    s32 col;
    s32 row;
    u8 b9;
    u8 b8;

    k4 = func_0201ead8();
    k5 = func_0201eae8();
    v = func_0201eac8();
    t = func_020ca450();
    q = *(u8 **)(p + 0x720);

    if (q == 0) {
        return;
    }
    if (((Fl *)(q + 0x9c))->f1 == 0) {
        return;
    }
    if (((Fl *)(q + 0x9c))->f0 != 0) {
        return;
    }
    if (*(u32 *)(q + 0x88) == 0) {
        return;
    }
    r9 = t & 2;
    if (r9) {
        if (func_020e0cc0(0x71) == 3) {
            k4 = 2;
        }
    }
    if (k4 == 0 && (t & 0xe) != 0) {
        if (func_020ca3f8(&b9, &b8) != 0) {
            if (func_020ca90c(0, b9, b8) == 0) {
                u8 *o;
                s32 lr;
                s32 cc;
                s32 rr;
                u32 tt;
                col = _s32_div_f(b9 - *(s16 *)(q + 0x8c) - *(s16 *)(q + 0x1c), *(s16 *)(q + 0x90));
                row = _s32_div_f(b8 - *(s16 *)(q + 0x8e) - *(s16 *)(q + 0x1e), *(s16 *)(q + 0x92));
                o = *(u8 **)(q + 0x88);
                if (o == 0) {
                    lr = 0;
                } else {
                    lr = *(s16 *)(o + 0xa8) + *(s16 *)(o + 0xa2) + *(s16 *)(o + 0x9e) * (*(s16 *)(o + 0xa6) + *(s16 *)(o + 0xa4));
                }
                cc = lr % 20;
                rr = lr / 20;
                tt = t & 4;
                if (tt) {
                    *(s32 *)(p + 0x6cc) = lr;
                }
                if (lr != *(s32 *)(p + 0x6cc)) {
                    *(s32 *)(p + 0x6cc) = -1;
                }
                if (cc != col) {
                    if (tt) {
                        if (cc > col) {
                            k4 |= 0x20;
                        } else {
                            k4 |= 0x10;
                        }
                    }
                    if (cc > col) {
                        k5 |= 0x20;
                    } else {
                        k5 |= 0x10;
                    }
                }
                if (rr != row) {
                    if (tt) {
                        if (rr > row) {
                            k4 |= 0x40;
                        } else {
                            k4 |= 0x80;
                        }
                    }
                    if (rr > row) {
                        k5 |= 0x40;
                    } else {
                        k5 |= 0x80;
                    }
                }
                if (r9) {
                    if (*(s32 *)(p + 0x6cc) == lr) {
                        k4 = 1;
                        k5 = k4;
                    }
                }
            }
        }
    }
    func_020b472c(*(u8 **)(q + 0x88), k4, k5, v, t);
}
