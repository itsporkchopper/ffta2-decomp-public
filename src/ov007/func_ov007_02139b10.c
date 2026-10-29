#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u16 a;
    u8 b;
    u8 pad;
} E;
typedef struct {
    u8 n;
    u8 pad;
    E e[4];
} L;
typedef struct {
    u8 pad[0x8];
    u32 f8;
} Obj;
typedef struct {
    u8 pad0[8];
    u8 n0;
    u8 pad1;
    struct { u16 a; u8 b; u8 pad; } e0[2];
    u8 n1;
    struct { u8 a; u8 b; } e1[4];
    u8 n2;
    u8 e2[4];
} T;
extern u8 data_ov007_0214263a[];
extern u8 data_ov007_02142632[];
extern u8 data_ov007_02142662[];
extern u8 data_ov007_02142692[];
extern u32 func_020e524c(u32 a);
extern Obj *func_020b1888(void *a, u32 b);
extern void func_020b0c04(void *a, u32 b);
extern void func_020b039c(void *a);
extern void func_ov007_02139868(void *a, u32 b, void *c, void *d, u32 e);

typedef struct {
    u8 pad[0x3f8];
    T *p3f8;
    u32 f3fc;
    u32 f400;
} S;

void func_ov007_02139b10(S *a, u32 b) {
    u8 *pb;
    u16 *pa;
    u8 *pf;
    L l;
    u8 ff;
    signed long i;
    Obj *o;
    u32 r;
    if (a->p3f8 == 0) {
        return;
    }
    r = func_020e524c(a->f400);
    l.n = a->p3f8->n0;
    i = 0;
    pa = &l.e[0].a;
    pb = &l.e[0].b;
    goto C1;
B1:
    pa[i * 2] = a->p3f8->e0[i].a;
    pb[i * 4] = a->p3f8->e0[i].b;
    func_020b0c04(func_020b1888((u8 *)a + 0x24, *(u16 *)(data_ov007_0214263a + i * 10)), r);
    i++;
C1:
    if (i < l.n) goto B1;
    ff = 0xff;
    pf = &l.e[0].b;
    goto F1;
G1:
    pf[i * 4] = ff;
    i++;
F1:
    if (i < 4) goto G1;
    func_ov007_02139868(a, 0, data_ov007_02142632, &l, b);
    l.n = a->p3f8->n1;
    i = 0;
    pa = &l.e[0].a;
    pb = &l.e[0].b;
    goto C2;
B2:
    pa[i * 2] = a->p3f8->e1[i].a;
    pb[i * 4] = a->p3f8->e1[i].b;
    i++;
C2:
    if (i < l.n) goto B2;
    ff = 0xff;
    pf = &l.e[0].b;
    goto F2;
G2:
    pf[i * 4] = ff;
    i++;
F2:
    if (i < 4) goto G2;
    func_ov007_02139868(a, 1, data_ov007_02142662, &l, b);
    l.n = a->p3f8->n2;
    i = 0;
    pa = &l.e[0].a;
    pb = &l.e[0].b;
    goto C3;
B3:
    pa[i * 2] = a->p3f8->e2[i];
    pb[i * 4] = 0xff;
    i++;
C3:
    if (i < l.n) goto B3;
    ff = 0xff;
    pf = &l.e[0].b;
    goto F3;
G3:
    pf[i * 4] = ff;
    i++;
F3:
    if (i < 4) goto G3;
    func_ov007_02139868(a, 2, data_ov007_02142692, &l, b);
    o = func_020b1888((u8 *)a + 0x24, 0x3f);
    o->f8 &= ~0x400000;
    func_020b039c(o);
    o = func_020b1888((u8 *)a + 0x24, 0x40);
    o->f8 &= ~0x400000;
    func_020b039c(o);
}
