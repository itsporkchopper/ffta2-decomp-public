#include "types.h"
typedef struct Nd { struct Nd *next; u32 f4, f8, fc; u8 *f10; } Nd;
extern void *func_0205d820(void *o);
extern s32 func_02065d94(void *o);
extern Nd *func_020415ec(Nd *l, Nd *n);
extern Nd *func_02041624(Nd *l, void *k);
extern void func_0203e398(u32 a, void *b);
extern void func_0201f188(void *p);
extern void func_020e7010(void *p);
extern void func_0205ef2c(void *o);
extern void func_0201dcb8(u32 p);
extern void func_020925ec(u32 p);
extern void func_02009594(void *a, s32 b, s32 c);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void func_0205cddc(u8 *a, u8 *o)
{
    Nd *n;
    Nd *nx;
    Nd **slot;
    s32 i;
    if (func_02065d94(func_0205d820(o)) != 0) {
        i = 0;
        goto c1;
    b1:
        slot = (Nd **)(a + i * 4 + 0x2000);
        n = slot[0x5b4 / 4];
        goto c2;
    b2:
        slot[0x5b4 / 4] = func_020415ec(slot[0x5b4 / 4], n);
        func_0203e398(*(u32 *)(a + 0x25a4), n->f10);
        n->f10 = 0;
        n->fc = 0;
        n = slot[0x5b4 / 4];
    c2:
        if (n != 0) goto b2;
        i++;
    c1:
        if (i < 5) goto b1;
        func_0201f188(*(void **)(a + 0x25b0));
        func_0201f188(*(void **)(a + 0x25ac));
        *(u32 *)(a + 0x25ac) = 0;
        *(u32 *)(a + 0x25b0) = 0;
        *(u32 *)(a + 0x25a8) = 0;
    }
    func_020e7010(func_0205d820(o));
    func_0205ef2c(o);
    *(Nd **)(a + 0x25a0) = func_020415ec(*(Nd **)(a + 0x25a0), (Nd *)o);
    n = *(Nd **)(o + 0x78);
    goto c3;
b3:
    nx = n->next;
    *(Nd **)(o + 0x78) = func_020415ec(*(Nd **)(o + 0x78), n);
    if (func_02041624(*(Nd **)(n->f10 + 0x150), o + 0x1c) != 0) {
        *(Nd **)(n->f10 + 0x150) = func_020415ec(*(Nd **)(n->f10 + 0x150), (Nd *)(o + 0x1c));
    }
    func_0203e398(*(u32 *)(a + 0x25a4), n->f10);
    n->f10 = 0;
    n->fc = 0;
    n = nx;
c3:
    if (n != 0) goto b3;
    if (*(u32 *)(o + 0xf0) != 0) {
        func_0201dcb8(*(u32 *)(o + 0xf0));
        *(u32 *)(o + 0xf0) = 0;
    }
    n = *(Nd **)(o + 0x7c);
    goto c4;
b4:
    nx = n->next;
    *(Nd **)(o + 0x7c) = func_020415ec(*(Nd **)(o + 0x7c), n);
    if (func_02041624(*(Nd **)(n->f10 + 0x150), o + 0x1c) != 0) {
        *(Nd **)(n->f10 + 0x150) = func_020415ec(*(Nd **)(n->f10 + 0x150), (Nd *)(o + 0x1c));
    }
    func_0203e398(*(u32 *)(a + 0x25a4), n->f10);
    n->f10 = 0;
    n->fc = 0;
    n = nx;
c4:
    if (n != 0) goto b4;
    if (*(u32 *)(o + 0x88) != 0) func_0201f188(*(void **)(o + 0x88));
    if (*(u32 *)(o + 0xc0) != 0) {
        func_020925ec(*(u32 *)(o + 0xc0));
        func_0201f188(*(void **)(o + 0xc0));
    }
    if (*(u32 *)(o + 0xe4) != 0) func_0201f188(*(void **)(o + 0xe4));
    func_02009594(o, 0, 0xf8);
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
