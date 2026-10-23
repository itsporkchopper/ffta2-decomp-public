#include "types.h"

typedef struct { s32 x, y, z, w; } V4;
typedef struct { s32 x, y, z; } P3;
typedef struct { s16 x, y, z; } S3;
typedef struct { s32 a, b; u8 c, d, e; } R;
typedef struct {
    s32 f0; u8 f4; u8 p5[7];
    s32 fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} T;
typedef struct {
    u8 p0[0x10]; s32 f10, f14; u8 p18[0x28 - 0x18]; s32 f28; u8 p2c[0x30 - 0x2c];
    u8 pad30[0x8]; s32 *f38; u8 col[4];
    u16 f40; u8 f42; u8 p43; s32 f44;
    u16 flags; u8 p4a[2]; s32 f4c, f50;
} S;
typedef struct {
    u8 p0[0x40]; s32 f40, f44, f48, f4c, f50, f54, f58, f5c; u8 p60[0xc]; u8 f6c;
    u8 p6d[0x80 - 0x6d];
} E;

extern const s16 data_02114774[];

extern E *func_0203407c(void *o, u32 idx, s32 mode);
extern u8 func_ov000_01ffcf68();
extern void func_ov000_01ffea18(void *o, void *a, void *b);
extern void func_ov000_01ffeb28(void *o, void *a, void *b);
extern void func_0203412c(void *o, void *e, void *r);
extern s16 *func_ov000_01ffb4cc();
extern s16 *func_ov000_01ffb4d8();
extern s32 *func_ov000_01ffb4e4();
extern void func_02000e98(void *m, void *v, s32 sn, s32 cs);
extern void func_02001500(void *v, void *m, void *o);
extern void func_02001ff8(void *m, s32 x, s32 y, s32 z);
extern void func_02001ec0(void *m);
extern void func_02002018(void *a, void *b, s32 x, s32 y, s32 z);
extern void func_ov000_01ffcab4(void *a, void *b, void *c, u16 col, void *pts, s32 s2c, s32 s44, s32 s4c, s32 s50, s32 z1, s32 z2, s32 one);

s32 func_02034164(void *obj, S *s, s32 mode)
{
    V4 v[4];
    R r;
    T ta;
    s32 ma[16];
    S3 pa[4];
    P3 pta[4];
    s32 m[9];
    s32 v3[3];
    T tb;
    s32 mb[16];
    S3 pb[4];
    P3 ptb[4];
    u8 col[4];
    s32 f24, f28;
    s32 s2c;
    E *e;
    u8 cnt;
    s32 i;

    f28 = 0;
    f24 = 0;
    e = func_0203407c(obj, s->f40, mode);
    if (e == 0) return 0;
    s2c = func_ov000_01ffcf68();
    if (((u32)s->flags << 23) >> 31 == 1) {
        cnt = 0;
        for (;;) {
            if (e->f6c & 2) break;
            e = (E *)((u8 *)e + 0x80);
            if (e->f6c & 1) break;
            cnt = cnt + 1;
        }
        if (cnt == 3) {
            f28 = 1;
        } else if (cnt == 1) {
            f24 = 1;
        }
        e = func_0203407c(obj, s->f40, mode);
        if (f28 != 0) {
            if (e->f40 > 0x100 || e->f44 > 0x100) {
                f28 = 0;
            } else if (e->f50 >= 0xf00 && e->f54 >= 0xf00) {
            } else {
                f28 = 0;
            }
        } else if (f24 != 0) {
            f24 = 0;
        }
    }
top:
    func_ov000_01ffea18(&v[0], e, (u8 *)s + 0x30);
    func_ov000_01ffea18(&v[1], (u8 *)e + 0x10, (u8 *)s + 0x30);
    func_ov000_01ffea18(&v[2], (u8 *)e + 0x20, (u8 *)s + 0x30);
    func_ov000_01ffea18(&v[3], (u8 *)e + 0x30, (u8 *)s + 0x30);
    if (((u32)s->flags << 27) >> 31 || ((u32)s->flags << 26) >> 31) {
        if (((u32)s->flags << 27) >> 31) {
            v[0].x = -v[0].x; v[1].x = -v[1].x; v[2].x = -v[2].x; v[3].x = -v[3].x;
        }
        if (((u32)s->flags << 26) >> 31) {
            v[0].y = -v[0].y; v[1].y = -v[1].y; v[2].y = -v[2].y; v[3].y = -v[3].y;
        }
    }
    func_ov000_01ffeb28(col, (u8 *)e + 0x60, (u8 *)s + 0x3c);
    if (col[3] <= 1) return 1;
    func_0203412c(obj, e, &r);
    return 1;
}
