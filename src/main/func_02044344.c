#include "types.h"
typedef struct {
    u32 h;
    u8 x;
    u8 y;
    s16 s6;
    u8 r;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 w;
    u8 hh;
    s32 lim;
} S;
extern s32 func_02011d18(s32 x);
extern s32 func_02090384(void *out, u8 a, u8 b);
extern s32 func_020428b4(void *p);
extern BOOL func_02044270(void *p);
extern BOOL func_020442dc(void *p);
extern s32 func_0205d2f4(u32 h, u8 a, u8 b, u8 c, u8 d);
extern s32 func_020672ec(void);
extern s32 func_0205d784(s32 base, u8 a, u8 b);
extern u32 func_0205d820(void);
BOOL func_02044344(S *s, s32 x, s32 y) {
    u8 buf[12];
    s32 d1 = func_02011d18(x - s->x);
    s32 d2 = func_02011d18(y - s->y);
    if (d1 + d2 > s->r) return 0;
    if (x < 0 || y < 0 || x >= s->w || y >= s->hh) return 0;
    if (func_02090384(buf, (u8)x, (u8)y) == 0) return 0;
    if (func_02011d18(func_020428b4(buf) - s->s6) > s->lim) return 0;
    if (func_02044270(buf) == 0) return 0;
    if (s->f1 == 0) {
        if (func_0205d2f4(s->h, s->x, s->y, (u8)x, (u8)y) != 0) return 0;
    }
    if (s->f0 != 0) {
        if (func_020442dc(buf) == 0) return 0;
        if (func_0205d784(func_020672ec() + 0x1b8 + 0x9c00, (u8)x, (u8)y) != 0) {
            { u32 r = func_0205d820(); if (r != s->h) return 0; }
        }
    }
    return 1;
}
