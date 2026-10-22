#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u8 arr[19];
    u8 b1f;
    u16 h20;
    u8 pad22;
    u8 b23;
    u16 h24;
    u8 b26;
    u8 b27;
} E;

typedef struct {
    u8 pad0[0x1c];
    u32 w1c;
    u32 w20;
    u8 pad24[0x1ec - 0x24];
    E e[1];
} G;

typedef struct {
    u32 pad[2];
    u32 w8;
} W;

extern G *data_ov009_02134e6c;
extern W *func_020b1888(void *a, u32 b);
extern void func_020afb64(void *w, u32 v);
extern void func_020afc78(void *w, u32 a, u32 v);
extern void func_020b020c(void *w, u32 s, u32 z);
extern void func_020b02dc(void *w, void *p, u32 z);
extern s32 func_020845d8(void);

u32 func_ov009_02132fc0(u32 a, void *p, u32 c, u32 idx)
{
    G *g;
    W *w;
    u8 *s;
    W *w2;
    E *e;
    s32 i;

    func_020afb64(func_020b1888(p, 0x5c), 0);
    g = data_ov009_02134e6c;
    if (g->w1c == 0) {
        return 1;
    }
    e = &g->e[idx];
    if (e->w0 == 0) {
        if (g->w20 != idx) {
            func_020afb64(func_020b1888(p, 0x2c), 1);
            func_020afb64(func_020b1888(p, 0x38), 0);
        } else {
            func_020afb64(func_020b1888(p, 0x2c), 0);
            func_020afb64(func_020b1888(p, 0x38), 1);
        }
        func_020afb64(func_020b1888(p, 0), 0);
        func_020afb64(func_020b1888(p, 0), 0);
        func_020afb64(func_020b1888(p, 0x16), 0);
        func_020afb64(func_020b1888(p, 0x44), 0);
        func_020afb64(func_020b1888(p, 0x46), 0);
        func_020afb64(func_020b1888(p, 0x49), 0);
        func_020afb64(func_020b1888(p, 0x4d), 0);
        func_020afb64(func_020b1888(p, 0x50), 0);
        func_020afb64(func_020b1888(p, 0x53), 0);
        func_020afb64(func_020b1888(p, 0x56), 0);
        func_020afb64(func_020b1888(p, 0x78), 0);
        w = func_020b1888(p, 0x5a);
        w->w8 &= ~0x400000;
        w = func_020b1888(p, 0x5b);
        func_020b020c(w, 0xcb8c, 0);
        w->w8 |= 0x400000;
        w = func_020b1888(p, 0x7a);
        w->w8 &= ~0x400000;
        w = func_020b1888(p, 0x7b);
        w->w8 &= ~0x400000;
    } else {
        if (g->w20 != idx) {
            func_020afb64(func_020b1888(p, 0), 1);
            func_020afb64(func_020b1888(p, 0x16), 0);
        } else {
            func_020afb64(func_020b1888(p, 0), 0);
            func_020afb64(func_020b1888(p, 0x16), 1);
        }
        func_020afb64(func_020b1888(p, 0x2c), 0);
        func_020afb64(func_020b1888(p, 0x38), 0);
        func_020afb64(func_020b1888(p, 0x44), 1);
        func_020afb64(func_020b1888(p, 0x46), 1);
        func_020afb64(func_020b1888(p, 0x49), 1);
        func_020afb64(func_020b1888(p, 0x4d), 1);
        func_020afb64(func_020b1888(p, 0x50), 1);
        func_020afb64(func_020b1888(p, 0x53), 1);
        func_020afb64(func_020b1888(p, 0x56), 1);
        w = func_020b1888(p, 0x78);
        if (e->h20 & 0x8000) {
            func_020afb64(w, 1);
        } else {
            func_020afb64(w, 0);
        }
        w = func_020b1888(p, 0x5a);
        w->w8 |= 0x400000;
        func_020afc78(func_020b1888(p, 0x49), 0, e->h24);
        func_020afc78(func_020b1888(p, 0x4d), 0, e->b26);
        func_020afc78(func_020b1888(p, 0x50), 0, e->b27);
        func_020afc78(func_020b1888(p, 0x53), 0, e->w4);
        func_020afc78(func_020b1888(p, 0x56), 0, e->w8);
        w2 = func_020b1888(p, 0x5a);
        i = 0;
        s = e->arr;
        goto cond;
    body:
        if (s[i] >= func_020845d8()) {
            s[i] = 2;
        }
        i++;
    cond:
        if (i < 20) goto body;
        e->b1f = 0;
        func_020b02dc(w2, e->arr, 0);
        func_020afc78(func_020b1888(p, 0x46), 0, e->b23);
        w = func_020b1888(p, 0x5b);
        w->w8 &= ~0x400000;
        w = func_020b1888(p, 0x7a);
        if ((e->h20 & 0xff) == 0) {
            w->w8 |= 0x400000;
        } else {
            w->w8 &= ~0x400000;
        }
        w = func_020b1888(p, 0x7b);
        if ((e->h20 & 0xff) == 1) {
            w->w8 |= 0x400000;
        } else {
            w->w8 &= ~0x400000;
        }
    }
    func_020afc78(func_020b1888(p, 0x44), 0, idx + 1);
    return 1;
}
