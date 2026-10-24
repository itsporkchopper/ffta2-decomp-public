#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct { s32 x, y, z; } V12;
typedef struct {
    u8 p0[0x14]; u16 h14, h16, h18;
    u8 p1[0x24 - 0x1a]; u32 f24, f28, f2c;
} O;
typedef struct {
    u8 p0[0x30]; V16 v30; V16 v40;
    u8 p1[0x1b1 - 0x50]; u8 m : 3;
} I;
typedef struct {
    V16 v0, v10;
    M64 m20;
    V16 v60, v70;
    V12 v80; s32 pad;
    M64 m90;
} L;
extern u8 data_02128c9c[];
extern V16 data_02128d4c;
extern u8 *func_021146c8(u32);
extern void func_ov000_01ffd224(void *);
extern void func_ov000_01ffd29c(void *, void *);
extern void func_ov000_01ffe980(void *, void *);
extern void func_ov000_01ffe528(void *, void *, void *);
extern void func_ov000_01ffd3bc(void *, u32);
extern void func_02001ec0(void *);
extern s32 func_020031a0();
extern void func_020363b0(void *, void *, void *, s32);
extern void func_02009650(void *, void *, u32);

s32 func_020351ec(O *o, I *in) {
    L l;
    u8 *b; u8 *a; u8 *c;
    a = func_021146c8(o->h16 * 16 + o->h16 * 16 + o->h18 * 8 + o->h14 * 16 + o->h18 * 16);
    b = a + o->h16 * 16 + o->h16 * 16 + o->h14 * 16;
    c = b + o->h18 * 8;
    switch (in->m) {
    case 4:
        l.v80.x = 0;
        l.v80.y = 0x1000;
        l.v80.z = 0;
        func_ov000_01ffd224(data_02128c9c);
        l.v70 = in->v30;
        func_ov000_01ffd29c(&l.v70, &l.v70);
        l.v60 = data_02128d4c;
        func_ov000_01ffe980(&l.v60, &l.v70);
        func_ov000_01ffe528(&l.m90, &l.v60, &l.v80);
        break;
    case 5:
        func_ov000_01ffd224(data_02128c9c);
        l.v10 = in->v30;
        func_ov000_01ffd29c(&l.v10, &l.v10);
        l.v0 = data_02128d4c;
        func_ov000_01ffe980(&l.v0, &l.v10);
        l.v0.w[1] = func_020031a0(l.v0.w[0], l.v0.w[2]);
        func_02001ec0(&l.m20);
        func_ov000_01ffd3bc(&l.m20, l.v0.w[1]);
        break;
    case 0: case 1: case 2: case 3:
        break;
    }
    func_020363b0((void *)o->f28, &in->v40, b, o->h18);
    func_02009650((void *)o->f2c, c, o->h18 << 3);
    func_02009650((void *)o->f24, a, o->h16 << 4);
    return 1;
}
