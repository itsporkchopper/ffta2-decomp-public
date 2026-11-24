#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0x108 - 0x1c];
    u32 w108;
} G;

typedef struct {
    u32 pad[2];
    u32 w8;
} W;

typedef struct {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} R;

extern G *data_ov010_021357a0;
extern R *func_020b1084(void *a, u32 b, u32 c, void *d);
extern void func_020b278c(void *a, s32 b, s32 c, u32 d, u32 e);
extern void func_020b25c8(void *a);
extern W *func_020b1888(void *a, u32 b);
extern void func_020b0bb8(void *a, u32 b);
extern void func_020b0e14(void *a);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 func_ov010_02133cb8(u8 *a, u32 *b)
{
    switch (*b) {
    case 1: {
        R *r;
        u32 v = data_ov010_021357a0->w18;
        if (a == 0) {
            r = 0;
        } else {
            r = func_020b1084(a + 0x24, v, 2, a);
        }
        func_020b278c(a, r->h4, r->h6, r->h8, r->ha);
        func_020b25c8(a);
        break;
    }
    case 8: {
        W *w = func_020b1888(a + 0x24, 0);
        func_020b0bb8(w, data_ov010_021357a0->w108 & 0xff);
        func_020b0e14(w);
        w->w8 |= 0x400000;
        break;
    }
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
