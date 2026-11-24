#include "types.h"

typedef struct {
    u8 p0[0x1a];
    u8 b1a;
    u8 p1b;
    u8 b1c;
    u8 p1d[0x17];
    u16 h34, h36, h38, h3a, h3c, h3e, h40, h42;
} O;

extern s32 Unit_GetProperty(O *o, s32 n);
extern s32 func_020b8ee0(O *o, s32 a, s32 b, s32 c, s32 mn, s32 mx);

static inline BOOL z6(O *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t1(O *o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
static inline BOOL t4(O *o) { return (Unit_GetProperty(o, 8) & 4) != 0; }
static inline BOOL t20(O *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }

s32 func_020b9054(O *o)
{
    s32 n;
    s32 s5, s6;

    if (z6(o)) {
        return 0;
    }
    n = Unit_GetProperty(o, 0xe) + 1;
    if (n > 99) {
        o->b1a = 99;
        return 0;
    }
    s5 = 0;
    s6 = 0;
    o->b1a = n;
    if (!t1(o)) {
        if (!t4(o)) {
            s6 = 1;
        }
    }
    if (s6 != 0) {
        if (!t20(o)) {
            s5 = 1;
        }
    }
    o->h36 = func_020b8ee0(o, 0x1e, 0x5f, 0x60, 0, s5 != 0 ? 999 : 9999);
    o->h3a = func_020b8ee0(o, 0x20, 0x61, 0x62, 0, 999);
    o->h34 = o->h36;
    o->h38 = 0;
    o->h3c = func_020b8ee0(o, 0x21, 0x65, 0x66, 1, 999);
    o->h3e = func_020b8ee0(o, 0x22, 0x67, 0x68, 1, 999);
    o->h40 = func_020b8ee0(o, 0x23, 0x69, 0x6a, 1, 999);
    o->h42 = func_020b8ee0(o, 0x24, 0x6b, 0x6c, 1, 999);
    o->b1c = func_020b8ee0(o, 0x11, 0x63, 0x64, 0x32, 0x95);
    return 1;
}
