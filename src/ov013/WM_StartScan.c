#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; } S;
typedef struct { u16 f0; u16 f2; u32 f4; u16 f8; u8 fa; u8 fb; u8 fc; u8 fd; u8 fe; u8 ff; } T;

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b, s32 c, s32 d);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 func_ov013_0213614c(T *t, s32 n);

s32 func_ov013_02136e74(s32 a, S *s)
{
    T t;
    s32 r;

    r = WirelessDriver_CheckAllowedStates(3, 2, 3, 5);
    if (r != 0) {
        return r;
    }
    if (s == 0) {
        return 6;
    }
    if (s->f0 == 0) {
        return 6;
    }
    if (s->f4 < 1 || s->f4 > 14) {
        return 6;
    }
    WirelessDriver_SetCommandCallback(0xa, a);
    t.f0 = 0xa;
    t.f2 = s->f4;
    t.f4 = s->f0;
    t.f8 = s->f6;
    t.fa = s->f8;
    t.fb = s->f9;
    t.fc = s->fa;
    t.fd = s->fb;
    t.fe = s->fc;
    t.ff = s->fd;
    r = func_ov013_0213614c(&t, 0x10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
