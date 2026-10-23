#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad[0x1c - 8];
    void *f1c;
} Q;

typedef struct {
    u8 b0;
    void *f4;
    u32 f8;
    u16 hc;
    u8 be;
    u8 bf;
    Q *f10;
} R;

typedef struct {
    u8 pad[0x170];
    R r;
    Q q;
} O;

extern u32 data_0211dee8[];
extern void func_020daa9c();
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020e5d28(void *o, void *p, s32 n);
extern void func_020e5d3c(void *o, s32 k, u32 v);
extern void func_020b278c(void *o, u16 a, u16 b, s32 c, u16 d);
extern void func_020b25c8(void *o);

void func_020dc6c4(O *o)
{
    Q *q = &o->q;
    R *r;

    func_02009594(q, 0, 0x20);
    q->f0 = data_0211dee8[8];
    q->f4 = data_0211dee8[9];
    q->f1c = o;
    r = &o->r;
    r->b0 = 0;
    r->f4 = func_020daa9c;
    r->f8 = 0;
    r->hc = 0;
    r->be = 0x20;
    r->bf = 0;
    r->f10 = q;
    func_020e5d28(o, (u8 *)o + 0xb0, 0x18);
    func_020e5d3c(o, 0xb, (u32)&o->r);
    func_020e5d3c(o, 0xe, 0x30000);
    func_020e5d3c(o, 5, 0x60);
    func_020e5d3c(o, 0x16, 0x20014);
    func_020e5d3c(o, 5, 0x72);
    func_020e5d3c(o, 0x16, 0x20015);
    func_020e5d3c(o, 5, 0x1e);
    func_020e5d3c(o, 0xd, 0);
    func_020b278c(o, 0, 0, 0x100, 0xc0);
    func_020b25c8(o);
}
