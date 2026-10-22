#include "types.h"

typedef struct { u32 w[9]; } D;
typedef struct {
    u8 pad[4];
    u8 f4;
    u8 f5;
    s8 f6;
    s8 f7;
    D d;
} E;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    s8 fa;
    u8 padb[0x2c - 0xb];
    E e[4];
} Q;
typedef struct { u8 p[0xc]; void (*cb)(s32); } Self;

extern s32 func_0210cf9c(s32 a);
extern s32 func_0210cee4(void);
extern s32 func_0210d52c(void *self, void *p, s32 a);
extern s32 func_0210d550(void *p);
extern s32 func_0210d59c(Q *q, s32 *out);
extern s32 func_0210d674(Q *q, s32 a);
extern s32 func_0210d93c(void *self, s32 a, void *b, s32 c);
extern void func_0208a6a4(void *p, s32 a, s32 b);
extern u32 func_0201eb88(s32 a);
extern s32 func_0210d6c4(Q *q);
extern void func_02091a9c(s32 a);
extern s32 func_ov014_02132fc0(void *self, s32 a, s32 b);
extern void func_0210d6f4(void *p, void *q);
extern s32 func_0210d770(void *self, s32 a, void *b, s32 c);
extern s32 func_0210d828(void *self, Q *q, s32 a, s32 b);
extern void func_0201e80c(void *self, s32 *h, s32 v);
extern void func_0210ceb4(s32 a);

#pragma opt_propagation off
s32 func_ov014_02133100(void *self, u8 *p, s32 arg)
{
    struct { s32 idx; s32 n; s32 h; s32 t; } st;
    s32 r4;
    s32 r5;
    Q *q;
    u8 *r7;
    E *ent;
    s32 r11;
    D *src;
    D *dst;

    if (func_0210cf9c(arg) < 0) return 1;
    r4 = func_0210cee4();
    if (func_0210d52c(self, p, arg) == 1) return 1;
    st.idx = func_0210d550(p);
    q = &((Q *)p)[st.idx];
    if (func_0210d59c(q, &st.t) == 0) return 1;
    r5 = func_0210d674(q, r4);
    r7 = p + 0x35c0;
    if (func_0210d93c(self, r5, r7, arg) == 1) return 1;
    r7 += 8;
    func_0208a6a4(r7 + 0x2694, 0x38, 1);
    r7[0x2797] = func_0201eb88(0) % 20;
    st.n = func_0210d6c4(q);
    if (r5 >= 0) {
        q->e[r5].f5 = 1;
    }
    r11 = 0x2c * st.n;
    ent = (E *)((u8 *)q->e + r11);
    ent->f4 = 1;
    ent->f5 = 0;
    ent->f6 = r4;
    ent->f7 = -1;
    q->f4 += 1;
    q->fa = r4;
    func_02091a9c(r4 + 1);
    st.h = func_ov014_02132fc0(self, 0x90a5, 0x40);
    src = &q->e[r5].d;
    dst = (D *)((u8 *)q + r11 + 0x34);
    *dst = *src;
    func_0210d6f4(p + 0x1b8, r7);
    if (func_0210d770(self, st.n, p + 0x1b8, arg) == 1) {
        func_0201e80c(self, &st.h, 0);
        return 1;
    }
    if (func_0210d828(self, q, (st.idx + 1) & 1, arg) == 1) {
        func_0201e80c(self, &st.h, 0);
        return 1;
    }
    func_0201e80c(self, &st.h, 0);
    func_0210ceb4(0);
    return 0;
}
#pragma opt_propagation reset
