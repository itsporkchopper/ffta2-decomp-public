#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Pool;

typedef struct {
    u32 w[22];
} Blk;

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
} Src;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 pad14[(0x44 - 0x14) / 4];
    s32 f44;
    s32 f48;
    s32 f4c;
    u32 pad50;
    u32 f54;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u32 f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9c;
} Cmd;

typedef struct { s16 x0, y0, x1, y1; } R;
typedef struct { s16 x[4]; s16 y[4]; s32 a[4]; s32 b[4]; } Q;
typedef struct { s32 x, y, z; } V3;
typedef struct { u32 u, v, w; } Uv;

#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16) << 16)
#define PL(v) ((u32)((s32)((v) << 8) >> 16) << 16 >> 16)

typedef struct { u8 pad[8]; u32 f8; } Qd;
extern Pool *data_027e1070;
extern Blk data_027e117c;
extern u32 data_027e1174[];
typedef struct { u32 w[4]; } L4;
extern L4 data_ov000_01fffd44;
extern u8 data_027e1074[];
extern u8 data_027e1244[];
extern u32 func_ov000_01ffcf68(void);
extern void func_02004bac(void *);
extern void func_02004bc8(void *);
extern void func_02004c1c(u32, Qd *);
extern void *func_0203c118(void);
extern u32 func_02004f78(void *);
extern void func_02009568(void *, void *);
extern void func_ov000_01ffaf1c(void *, u32, u32, u32);
extern Q *func_01ffa5b4(Q *q, R *rects, s32 n, Q *out);

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void func_ov000_01ffbfac(Src *p, u32 a1, Qd *q, s32 hw, s16 hh, u32 w1, Uv *uv, u32 idx, R *rects, u8 n)
{
    L4 L; /*D*/
    s32 nx; /*D*/
    s32 y; /*D*/
    s32 x; /*D*/
    s32 ny; /*D*/
    V3 c[4]; /*D*/
    Cmd *r4; /*D*/
    Q *r5; /*D*/
    Cmd *r6; /*D*/
    Q out[20]; /*D*/
    Q *end; /*D*/
    Q in; /*D*/
    s32 i; /*D*/

    L = data_ov000_01fffd44;
    r4 = (Cmd *)data_027e1070->f8;
    data_027e1070->f8 = (u32)r4 + 0xa0;
    if (data_027e1070->f8 - data_027e1070->f0 > data_027e1070->f4) return;
    *(vu32 *)0x4000440 = 0;
    func_02004bac(data_027e1074);
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    func_02004bc8(data_027e1244);
    q->f8 += L.w[idx];
    func_02004c1c(a1, q);
    do { } while (func_02004f78((u8 *)r4 + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    func_02004bac(func_0203c118());
    x = hw >> 5;
    nx = -x;
    y = hh >> 5;
    ny = -y;
    *(vu32 *)0x4000440 = 2;
    c[0].x = nx;
    c[1].x = nx;
    c[0].y = ny;
    c[0].z = 0;
    c[1].y = y;
    c[1].z = 0;
    c[2].x = x;
    c[2].y = y;
    c[2].z = 0;
    c[3].x = x;
    c[3].y = ny;
    c[3].z = 0;
    i = 0;
    goto lc;
lb:
    in.x[i] = c[i].x;
    in.y[i] = c[i].y;
    in.a[i] = uv[i].u;
    in.b[i] = uv[i].v;
    i++;
lc:
    if (i < 4) goto lb;
    r5 = out;
    end = func_01ffa5b4(&in, rects, n, r5);
    goto wc;
wb:
    {
        r6 = (Cmd *)data_027e1070->f8;
        data_027e1070->f8 = (u32)r6 + 0xa0;
        if (data_027e1070->f8 - data_027e1070->f0 > data_027e1070->f4) return;
        *(Blk *)r6 = data_027e117c;
        r6->f4 = (p->f0 << 4) | 0xc0 | (func_ov000_01ffcf68() << 24) | (p->b4 << 16);
        r6->f8 = (p->f28 >> 3) | (p->fc << 26) | (p->f10 << 30) | (p->f14 << 20)
               | (p->f18 << 23) | (p->f1c << 16) | (p->f20 << 18) | (p->f24 << 29);
        r6->fc = p->f30 >> (4 - (p->f2c == 2));
        func_02009568((u8 *)r4 + 0x14, (u8 *)r6 + 0x14);
        r6->f54 = 1;
        r6->f58 = 0x22232220;
        r6->f70 = 0x22232223;
        r6->f8c = 0x23;
        r6->f5c = w1;
        r6->f60 = PL(r5->a[0]) | PK(r5->b[0]);
        r6->f64 = (u16)r5->x[0] | ((u16)r5->y[0] << 16);
        r6->f68 = 0;
        r6->f6c = PL(r5->a[1]) | PK(r5->b[1]);
        r6->f74 = (u16)r5->x[1] | ((u16)r5->y[1] << 16);
        r6->f78 = 0;
        r6->f7c = PL(r5->a[2]) | PK(r5->b[2]);
        r6->f80 = (u16)r5->x[2] | ((u16)r5->y[2] << 16);
        r6->f84 = 0;
        r6->f88 = PL(r5->a[3]) | PK(r5->b[3]);
        r6->f90 = (u16)r5->x[3] | ((u16)r5->y[3] << 16);
        r6->f94 = 0;
        r6->f98 = data_027e1174[0];
        r6->f9c = data_027e1174[1];
        func_ov000_01ffaf1c(r6, 0xa0, q->f8, idx);
        r5++;
    }
wc:
    if (r5 != end) goto wb;
}
