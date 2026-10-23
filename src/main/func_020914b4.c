#include "types.h"
typedef struct { u8 pad[0xf]; u8 f0f; u8 pad2[8]; u32 f14; u32 f18; } O;
typedef struct { u32 f0; u32 f4; O *o; } H;
typedef struct { H *f0; } G;
typedef struct { u8 pad[0x14]; u32 f14; s32 f : 1; } O2;
extern G *data_0212eec8;
extern void func_02093ea0(u8);
extern void func_02093e70(u8);
extern void func_0201f188();
extern void func_0201dcb8();
void func_020914b4(H *h)
{
    O2 *o;
    if (h == (H *)-1) return;
    o = (O2 *)h->o;
    func_02093ea0(((u8 *)o)[0xf]);
    func_02093e70(((u8 *)o)[0xf]);
    if (o->f != 0) {
        func_0201f188(o->f14);
        o->f = 0;
    }
    if (h == data_0212eec8->f0) data_0212eec8->f0 = 0;
    func_0201f188(o);
    h->o = 0;
    func_0201dcb8(h);
}
