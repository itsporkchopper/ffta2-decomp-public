#include "types.h"
#pragma opt_lifetimes off
typedef struct {
    u16 id;
    u8 mode;
    u8 v;
} Ent;
typedef struct {
    u16 w0;
    u8 pad2[3];
    u8 cnt;
    struct {
        u16 id;
        u8 v;
        u8 pad;
    } e[1];
} Src;
typedef struct {
    u8 pad[0x7c];
    u8 *p7c;
} Q;
typedef struct {
    u8 pad[0x14];
    Q *p14;
} P;
typedef struct {
    u8 pad[0x84];
    u8 f84;
    u8 pad2[0x2ec - 0x85];
    u32 f0 : 1;
    s32 f1 : 1;
    Src *p2f0;
    Ent ents[4];
    u8 pad4[0x308 - 0x304];
    u8 f308;
    u8 pad5[0x3ec - 0x309];
    Q *p3ec;
    u8 pad6[0x3f6 - 0x3f0];
    u8 f3f6;
    u8 pad7[0x400 - 0x3f7];
    u32 f400;
} S;
extern u32 data_02131b8c;
extern P *func_020b1888(void *a, u32 b);
extern u32 func_020b3968(Q *q);
extern void func_020b38ec(Q *q, s32 index);
extern void func_020b18dc(void *a, u32 b);
extern void func_020b3790(Q *q, void *cb);
extern u32 func_020e524c(u32 a);
extern void func_020b0c04(void *a, u32 b);
extern u32 func_ov007_0213a3bc(void);

void func_ov007_0213a578(S *a) {
    Ent *e;
    u8 *t;
    s32 i;
    Src *s;
    u32 n;
    a->p3ec = func_020b1888((u8 *)a + 0x24, 0x65)->p14;
    if (a->f3f6 == 0) {
        a->f3f6 = func_020b3968(a->p3ec);
        *(u16 *)((u8 *)a->p3ec + 0x98) = 0;
        func_020b38ec(a->p3ec, 0);
    }
    t = a->p3ec ? a->p3ec->p7c : 0;
    if (t != 0) {
        func_020b18dc(t + 0x24, 0x3e);
    }
    func_020b3790(a->p3ec, func_ov007_0213a3bc);
    if (a->f84 != 0) {
        return;
    }
    s = (Src *)func_020e524c(a->f400);
    t = a->p3ec ? a->p3ec->p7c : 0;
    func_020b0c04(func_020b1888(t + 0x24, 3), (u32)s);
    a->f308 = 0;
    a->f0 = 0;
    n = a->p2f0->w0;
    if (n != 0) {
        data_02131b8c = n;
        e = a->ents;
        n = a->f308;
        e[n].id = 0xaffa;
        e[n].mode = 0;
        e[n].v = 0xff;
        a->f308++;
        a->f0 = 1;
    }
    e = a->ents;
    i = 0;
    goto cond;
body:
    n = a->f308;
    e[n].id = s->e[i].id + 0x2af8;
    e[n].mode = 1;
    e[n].v = a->p2f0->e[i].v;
    i++;
    a->f308++;
cond:
    s = a->p2f0;
    if (i < s->cnt) goto body;
}
