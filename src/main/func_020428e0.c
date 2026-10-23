#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[2];
    u32 fl;
    u8 b8;
} P;

static inline s32 is2(P *p)
{
    s32 t;
    switch (p->b1) { default: t = 0; break; case 2: t = 1; break; }
    return t;
}

s32 func_020428e0(P *a, P *b)
{
    s32 r = b->b1;
    if (is2(a) != 0 && (b->fl & 2)) {
        r -= 1;
    }
    r <<= 4;
    if (b->fl & 0x40) {
        r -= (b->b8 << 4) >> 1;
    }
    return r;
}
