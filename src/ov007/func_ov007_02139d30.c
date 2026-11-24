#include "types.h"
#pragma opt_lifetimes off
extern u8 *func_020cb288(u32 a);
extern void *UiElement_FindById(void *a, u32 b);
extern void func_020b020c(void *a, u32 b, u32 c);
extern void func_020b039c(void *a);
extern u32 func_ov007_021364c0(u32 a);
extern u32 func_ov007_0213647c(u32 a, u32 b);

void func_ov007_02139d30(u8 *a, u32 b) {
    u8 *t;
    void *o;
    u16 v;
    u32 i;
    t = func_020cb288(*(u16 *)(a + 0x88));
    if (t == 0) {
        return;
    }
    o = UiElement_FindById(a + 0x24, 0x43);
    if (b) {
        func_020b020c(o, 0x4282, 0);
    } else {
        func_020b039c(o);
    }
    v = t[0x2d] + 0x428b;
    o = UiElement_FindById(a + 0x24, 0x44);
    if (b) {
        func_020b020c(o, v, 0);
    } else {
        func_020b039c(o);
    }
    o = UiElement_FindById(a + 0x24, 0x46);
    if (b) {
        func_020b020c(o, 0x4283, 0);
    } else {
        func_020b039c(o);
    }
    v = func_ov007_021364c0(*(u16 *)(a + 0x88)) ? 0x4284 : 0x4285;
    o = UiElement_FindById(a + 0x24, 0x67);
    if (b) {
        func_020b020c(o, v, 0);
    } else {
        func_020b039c(o);
    }
    v = func_ov007_0213647c(*(u16 *)(a + 0x88), 0) ? 0x4289 : 0x428a;
    o = UiElement_FindById(a + 0x24, 0x6c);
    if (b) {
        func_020b020c(o, v, 0);
    } else {
        func_020b039c(o);
    }
}
