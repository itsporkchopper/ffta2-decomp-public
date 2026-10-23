#include "types.h"

typedef struct { u8 pad[0x10]; u32 f10; u32 f14; } E;
typedef struct { u8 pad[0x10]; u8 f10[0x14]; s16 h24; s16 h26; s16 h28; u8 pad2[0x3a]; u16 h64; u16 h66; u16 h68; u8 pad3[2]; u32 f6c; u8 b70; } Q;
typedef struct { u16 a, b, c; } V3s;
typedef struct { void *f0; u8 pad[0x10]; u8 *f14; } O;
typedef struct { u8 pad[0x38]; u32 f38; } Z;

extern void func_0206e018(u32 a, u8 *b, u8 *c);
extern E *func_0207b998(Z *z);
extern E *func_0207b9a0(Z *z, E *e);
extern u32 func_0205d828(void *a, u32 b);
extern void func_0205b654(void *a, u32 b);
extern Q *func_020427b8(u32 n);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_0206df80(u32 a, void *b);
extern void func_0206e078(u32 a, u16 *b, u16 *c, u16 *d);
extern u8 func_0206deac(u32 a);
extern void func_0206df54(u32 a, void *b);
extern u32 func_020475bc(s32 a, s32 b);
extern void func_02047564(u32 a, s8 *b, s8 *c);
extern void *func_020415a0(void *a, void *b);

void func_0207d2a4(O *o, Z *z) {
    u8 b[4];
    s8 s[2];
    E *e;
    Q *q;
    u32 r;
    void *r2;
    if (z->f38 == 0) return;
    func_0206e018(z->f38, &b[3], &b[2]);
    e = func_0207b998(z);
    goto cond;
body:
    if (e->f14 != 0) {
        func_0205b654(o->f14 + 0x1b8 + 0x9c00, func_0205d828(o->f14 + 0x1b8 + 0x9c00, e->f10));
        q = func_020427b8(0x74);
        func_02009594(q, 0, 0x74);
        func_0206df80(e->f14, q->f10);
        *(V3s *)&q->h64 = *(V3s *)&q->h24;
        func_0206e078(e->f10, &q->h64, &q->h66, &q->h68);
        q->b70 = func_0206deac(e->f10);
        q->f6c = e->f10;
        func_0206df54(e->f10, q->f10);
        func_0206e018(e->f14, &b[1], &b[0]);
        r = func_020475bc((s16)(b[3] - b[1]), (s16)(b[3] - b[0]));
        func_02047564(r, &s[1], &s[0]);
        q->h24 += s[1] << 3;
        q->h28 += s[0] << 3;
        o->f0 = func_020415a0(o->f0, q);
    }
    e = func_0207b9a0(z, e);
cond:
    if (e != 0) goto body;
}
