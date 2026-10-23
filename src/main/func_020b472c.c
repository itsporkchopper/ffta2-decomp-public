#include "types.h"

typedef struct W {
    u8 pad0[0x7c];
    u8 *f7c;
    u8 pad1[0x1e];
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
    u8 pad2[0x0a];
    u16 fb4;
    u16 fb6;
    u8 pad3[0x0c];
    s32 b0 : 4;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 rest : 26;
} W;

extern s32 func_020b3cf8(W *w, u16 *k, s32 a, s32 b, u16 x);
extern s32 func_020b39dc(W *w, s32 a, s32 b);
extern void func_020b1834(void *p);
extern s32 func_020b3630(W *w, s32 a);
extern void func_020b35bc(W *w, s32 a);

s32 func_020b472c(W *w, u16 k, s32 a, s32 b, u16 x)
{
    s32 cur;
    s32 lim;
    u8 *p;

    if (w == 0) {
        return 1;
    }
    if (!w->b4 || !w->b5) {
        return 1;
    }
    if (func_020b3cf8(w, &k, a, b, x) != 0) {
        s32 r = func_020b39dc(w, 0, 0);
        if (r != 0 && w != 0 && (p = w->f7c) != 0) {
            func_020b1834(p + 0x24);
        }
        func_020b3630(w, 0x8000);
        func_020b35bc(w, 3);
        return 1;
    }
    if (k & w->fb4) {
        if (w == 0) {
            cur = 0;
        } else {
            cur = w->f9e * (w->fa6 + w->fa4) + (w->fa8 + w->fa2);
        }
        lim = w != 0 ? w->fa0 : 0;
        if (cur < lim) {
            if (func_020b3630(w, 0x8001) == 0) {
                func_020b35bc(w, 0);
            } else {
                func_020b35bc(w, 2);
            }
            return 1;
        }
    } else if (k & w->fb6) {
        func_020b3630(w, 0x8002);
        func_020b35bc(w, 1);
        return 1;
    }
    return 0;
}
