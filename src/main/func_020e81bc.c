#include "types.h"

typedef struct V4 { s32 a, b, c, d; } V4;
typedef struct Gl { u8 pad[0x228]; u32 lo : 5; u32 b5 : 1; u32 b6 : 1; } Gl;
typedef struct T { u8 pad[0x10]; u32 w; u32 h; } T;
typedef struct K { u8 pad[0x150]; u8 f150; u8 pad2[3]; T *f154; } K;
typedef struct O {
    u8 f0; u8 pad1[0xf]; K *k; u8 pad2[0xe4];
    u32 f0f8; u32 padfc; s32 f100; s32 f104; u8 pad3[0xf0];
    s32 f1f8; s32 f1fc; u8 pad4[0x0c]; s32 f20c; s32 f210;
} O;

extern Gl *data_021289dc;
extern const s16 data_02114774[];
extern void func_02004b68(s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 func_0208f048(void);
extern s32 func_020f97d8(void);
extern s32 func_020f97e8(void);
extern void func_0208fac0(s16 *a, s16 *b);
extern s32 func_02002b60(s32 a, s32 b);
extern void func_02000c90(s32 *m, u32 a, u32 b);
extern void func_02000c9c(void *a, void *b, void *c);
extern void func_02083834(V4 v, s16 a, s16 b, s16 c, s16 d);

void func_020e81bc(O *o)
{
    V4 v;
    s32 m[4];
    s16 px;
    s16 py;
    s16 r5, r6, r7, r8;
    K *k;
    s32 a, b, cs, sn;
    s32 idx;
    T *t;

    r6 = r5 = 0;
    if (o->f0 == 0 || (k = o->k)->f150 == 0) return;
    func_02004b68(0x4000050, 8, 1, o->f20c, o->f210);
    a = o->f1f8 * 100;
    b = -o->f1fc * 100;
    r7 = -(s16)(a / 4096);
    r8 = -(s16)(b / 4096);
    if (func_0208f048() != 0 && func_020f97d8() == 0) {
        func_0208fac0(&px, &py);
        r7 = r7 + px;
        r8 = r8 + py;
    } else {
        r7 = r7 - 0x80;
        if (func_020f97e8() != 0) {
            r8 = r8 - 0x60;
        } else {
            r8 = r8 - 0x120;
        }
    }
    t = k->f154;
    if (t != 0) {
        u32 w = t->w;
        u32 h = t->h;
        r7 = r7 + (w >> 1);
        r8 = r8 + (h >> 1);
        r5 = (s32)(w << 15) >> 16;
        r6 = (s32)(h << 15) >> 16;
    }
    idx = ((u16)o->f0f8) >> 4;
    cs = data_02114774[idx * 2 + 1];
    sn = data_02114774[idx * 2];
    v.a = func_02002b60(cs, o->f100);
    v.b = func_02002b60(sn, o->f100);
    v.c = func_02002b60(-sn, o->f104);
    v.d = func_02002b60(cs, o->f104);
    {
        Gl *g = data_021289dc;
        s32 e5;
        if (g != 0) {
            e5 = g->b5;
            if (e5 != 1 && g->b6 != 1) goto end;
            if (e5 == 1 && g->b6 == 1) {
                func_02000c90(m, -0x1000, -0x1000);
                r7 = -0x80 - r7;
                r8 = -0x40 - r8;
            } else if (e5 == 1) {
                func_02000c90(m, -0x1000, 0x1000);
                r7 = -0x80 - r7;
            } else if (g->b6 == 1) {
                func_02000c90(m, 0x1000, -0x1000);
                r8 = -0x40 - r8;
            }
            func_02000c9c(&v, m, &v);
        }
    }
end:
    func_02083834(v, r5, r6, r7, r8);
}
