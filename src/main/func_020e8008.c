#include "types.h"

typedef struct V { s32 x, y, z, w; } V;
typedef struct K { u8 pad[0x49]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; } K;
extern V func_ov000_01fff130(void *k, s32 n);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_ov000_01ffe9b4(void *a, void *b);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(void *a, void *b);
extern s32 func_ov000_01ffed38(void *a, s32 b);
extern s32 func_ov000_01fff668(void *a, s32 b);
extern void func_ov000_01ffeb28(void *a, void *b, void *c);
extern void func_020e8778(void *a, void *b);
extern void func_0202fc14(s32 a, void *o);

void func_020e8008(u8 *o)
{
    V va;
    V vb;
    V vc;
    volatile s32 t;
    u8 *k = *(u8 **)(o + 0x10);
    s32 r;

    va = func_ov000_01fff130(k + 0x94, *(s32 *)(o + 0x28));
    *(V *)(o + 0x1f8) = va;
    func_ov000_01ffe94c(o + 0x1f8, o + 0x40);
    if (*(u32 *)(o + 8) != 0) {
        func_ov000_01ffd224(*(void **)(o + 8));
        func_ov000_01ffd29c(o + 0x1f8, o + 0x1f8);
    }
    *(V *)(o + 0x60) = *(V *)(o + 0x50);
    *(V *)(o + 0x50) = *(V *)(o + 0x1f8);
    vb = func_ov000_01fff130(k + 0xc8, *(s32 *)(o + 0x28));
    *(V *)(o + 0xf0) = vb;
    if (((K *)k)->b3) func_ov000_01ffe94c(o + 0xf0, o + 0xc0);
    vc = func_ov000_01fff130(k + 0xfc, *(s32 *)(o + 0x28));
    *(V *)(o + 0x100) = vc;
    if (((K *)k)->b2) func_ov000_01ffe9b4(o + 0x100, o + 0xe0);
    r = func_ov000_01ffed38(k + 0x130, *(s32 *)(o + 0x28));
    *(s32 *)(o + 0x20c) = r;
    if (r < 0) {
        *(s32 *)(o + 0x20c) = 0;
    } else if (r > 0x10) {
        *(s32 *)(o + 0x20c) = 0x10;
    }
    r = func_ov000_01ffed38(k + 0x140, *(s32 *)(o + 0x28));
    *(s32 *)(o + 0x210) = r;
    if (r < 0) {
        *(s32 *)(o + 0x210) = 0;
    } else if (r > 0x10) {
        *(s32 *)(o + 0x210) = 0x10;
    }
    {
        u8 *p = *(u8 **)(k + 0x154);
        if (p != 0 && *(u16 *)(p + 0x18) == 8) {
            r = func_ov000_01fff668(k + 0x50, *(s32 *)(o + 0x28));
            *(s32 *)(o + 0x1d4) = r;
            t = r;
            if (*(s32 *)(o + 0x1d0) != 0x10101010) {
                func_ov000_01ffeb28(o + 0x1d4, o + 0x1d4, o + 0x1d0);
            }
            func_020e8778(*(void **)(k + 0x154), o + 0x1d4);
        }
    }
    func_0202fc14(2, o);
}
