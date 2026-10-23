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

extern s16 func_0209235c(void);
extern s32 func_02090384(void *, u32, u32);

static inline s32 is2(P *p)
{
    s32 t;
    switch (p->b1) {
    default:
        t = 0;
        break;
    case 2:
        t = 1;
        break;
    }
    return t;
}

s32 func_02042924(s32 x, s32 y, P *p)
{
    struct {
        u32 a;
        u32 fl;
        u32 c;
    } buf;
    s32 h = func_0209235c();
    if (p == 0) {
        return h;
    }
    if (is2(p) == 0) {
        return h;
    }
    if (func_02090384(&buf, (u8)(x / 32), (u8)(y / 32)) == 0) {
        return h;
    }
    if (buf.fl & 4) {
        return h;
    }
    if (!(buf.fl & 2)) { return h; } else { h = (s16)(h - 16); } return h;
}
