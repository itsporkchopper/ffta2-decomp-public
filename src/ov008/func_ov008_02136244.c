#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 v[1];
    u8 pad1[0x19c - 6];
    u8 f19c;
    u8 f19d;
} P;
typedef struct { u32 a; P *p; } G;
typedef struct {
    u8 pad[0x84];
    u8 f : 1;
    u8 pad2[3];
    u32 o88;
    u32 o8c;
    u32 o90;
} O;
extern G data_ov008_02139b40;
extern u32 func_020850f8(u32 a, u32 b, u32 c);
extern void func_020b02dc(u32 a, u32 b, u32 c);
extern u32 func_0204b328(u32 a);

void func_ov008_02136244(O *o)
{
    u32 r;
    P *p;
    u16 *q;
    u32 fl;
    u32 x;
    if (!o->f) {
        return;
    }
    o->f = 0;
    p = data_ov008_02139b40.p;
    q = &p->v[p->f19d];
    fl = p->f19c;
    x = *q;
    if (fl != 0) {
        r = func_020850f8((u16)(x + 0x9858), 0, 0);
    } else {
        r = func_020850f8(0x9858, 0, 0);
    }
    func_020b02dc(o->o88, r, 0);
    if (r != 0) {
        r = func_0204b328(r);
    }
    func_020b02dc(o->o8c, r, 0);
    if (r != 0) {
        r = func_0204b328(r);
    }
    func_020b02dc(o->o90, r, 0);
}
