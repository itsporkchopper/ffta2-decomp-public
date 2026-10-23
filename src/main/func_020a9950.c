#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; void (*cb)(s32); } T;
extern struct { u16 h0; u16 h2; u8 a : 1; u8 b : 1; u8 c : 1; } data_021301ec;
extern struct { u8 pad[0x14]; u32 f14; } data_02130174;
extern struct { u8 pad[0x76d]; u8 f76d; } data_02130510x;
extern struct { u8 pad[0x1b0]; s32 f1b0; } data_02130510;
extern s32 func_020a9804(s32);
extern void func_020adf88(void);
extern void func_020a9670(void);
extern s32 func_020aa05c(void);
extern void func_020af770(s32);
extern s32 func_02084af8(s32, s32, s32);
extern s32 func_02084a98(s32);
extern void func_020af834(void);
extern void func_02084d38(s32);
extern void func_020af900(void);
extern s32 func_020ac110(void);
extern s32 func_020ac100(void);
extern void func_020883f4(s32, s32, s32);
extern void func_020bb9e0(s32, s32, void *, s32);
extern void func_020ae200(u32);
extern u32 func_02086094(s32, s32);
extern s32 func_020ae6a0(u32, u32);
extern void func_0208610c(u32);
extern void func_020880bc(s32, s32);
extern s32 func_02086dfc(s32);
void func_020a9950(T *s)
{
    u32 buf[6];
    s32 i;
    s32 r4, r5;
    u32 p, q;
goto c1;
b1: s->cb(1);
c1: if (func_020a9804(1) == 0) goto b1;
    data_02130174.f14 = 0xc;
    if (data_021301ec.b == 1) {
        *(u8 *)((u8 *)&data_02130510 + 0x76d) = 1;
        func_020adf88();
    }
    func_020a9670();
goto c2;
b2: s->cb(1);
c2: if (func_020aa05c() == 0) goto b2;
    func_020af770(0);
    r4 = func_02084af8(5, 0xe, 1);
    r5 = func_02084af8(5, 0xf, 1);
goto c3;
b3: s->cb(1);
c3: if (func_02084a98(0xe) != 2) goto b3;
goto c4;
b4: s->cb(1);
c4: if (func_02084a98(0xf) != 2) goto b4;
    if (data_021301ec.h0 != 0 && data_021301ec.b == 0) func_020af834();
    if (r4 != 0) func_02084d38(0xe);
    if (data_021301ec.h2 != 0 && data_021301ec.b == 0) func_020af900();
    if (r5 != 0) func_02084d38(0xf);
    if (data_021301ec.c == 1) {
w5:     if (func_020ac110() == 0) { s->cb(1); goto w5; }
    } else {
w6:     if (func_020ac100() == 0) { s->cb(1); goto w6; }
    }
    if (data_021301ec.b == 1) {
w7:     if (data_02130510.f1b0 != 1) { s->cb(1); goto w7; }
        func_020883f4(2, -4, 0);
        func_020bb9e0(2, 0, buf, 6);
        for (i = 0; i < 6; i++) {
            if (buf[i] != 0) func_020ae200(buf[i]);
        }
        p = func_02086094(5, 0xf00);
        q = func_02086094(5, 0xc0);
w8:     if (func_020ae6a0(p, q) == 0) { s->cb(1); goto w8; }
        func_0208610c(p);
        func_0208610c(q);
    }
    func_020880bc(2, 0x1e);
    if (func_02086dfc(2) == 0) s->cb(1);
    data_021301ec.a = 1;
}
