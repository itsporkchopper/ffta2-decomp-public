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
    u8 *p3f8;
    u32 f3fc;
    u32 f400;
} S;

#pragma opt_strength_reduction off
void func_ov007_02139b10(S *a, u32 b) {
    L l;
    s32 i;
    u32 r;
    Obj *o;
    u8 *pa;
    u8 *pb;
    if (a->p3f8 == 0) {
        return;
    }
    r = func_020e524c(a->f400);
    pa = (u8 *)&l + 6;
    pb = (u8 *)&l + 8;
    l.n = a->p3f8[8];
    i = 0;
    goto C1;
B1:
    *(u16 *)(pa + i * 4) = *(u16 *)(a->p3f8 + i * 4 + 0xa);
    pb[i * 4] = a->p3f8[i * 4 + 0xc];
    func_020b0c04(func_020b1888((u8 *)a + 0x24, *(u16 *)(data_ov007_0214263a + i * 10)), r);
    i++;
C1:
    if (i < l.n) goto B1;
    goto F1;
G1:
    pb[i * 4] = 0xff;
    i++;
F1:
    if (i < 4) goto G1;
    func_ov007_02139868(a, 0, data_ov007_02142632, &l, b);
    pa = (u8 *)&l + 6;
    pb = (u8 *)&l + 8;
    l.n = a->p3f8[0x12];
    i = 0;
    goto C2;
B2:
    *(u16 *)(pa + i * 4) = a->p3f8[i * 2 + 0x13];
    pb[i * 4] = a->p3f8[i * 2 + 0x14];
    i++;
C2:
    if (i < l.n) goto B2;
    goto F2;
G2:
    pb[i * 4] = 0xff;
    i++;
F2:
    if (i < 4) goto G2;
    func_ov007_02139868(a, 1, data_ov007_02142662, &l, b);
    pa = (u8 *)&l + 6;
    pb = (u8 *)&l + 8;
    l.n = a->p3f8[0x1b];
    i = 0;
    goto C3;
B3:
    *(u16 *)(pa + i * 4) = a->p3f8[i + 0x1c];
    pb[i * 4] = 0xff;
    i++;
C3:
    if (i < l.n) goto B3;
    goto F3;
G3:
    pb[i * 4] = 0xff;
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
#pragma opt_strength_reduction reset
