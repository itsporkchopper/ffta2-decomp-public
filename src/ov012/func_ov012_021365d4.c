#include "types.h"

typedef struct {
    u8 pad[0x86];
    u8 f86;
    u8 pad2[0x1e4 - 0x87];
    void *a;
    u32 pad3[3];
    void *c;
} O;

extern void func_ov012_02136548(O *);
extern void func_ov012_02136594(O *);
extern void func_ov012_0213633c(O *, u32);
extern u32 func_ov012_02134d34(void *, u16, u16);
extern void Sound_PlayMenuEffect(u32);
extern void func_ov012_02135b84(void *, u32);
extern void func_ov012_021364c0(O *);

void func_ov012_021365d4(O *o, s32 msg)
{
    u32 r;
    switch (msg) {
    case 0x0fffffff:
        func_ov012_02136548(o);
        return;
    case 0x10000000:
        func_ov012_02136594(o);
        return;
    case 0x10000001:
        func_ov012_0213633c(o, (u8)(o->f86 == 0 ? 2 : o->f86 - 1));
        return;
    case 0x10000002:
        func_ov012_0213633c(o, (u8)(o->f86 == 2 ? 0 : o->f86 + 1));
        return;
    default:
        r = func_ov012_02134d34(o->a, (u16)msg, (u16)(msg >> 16));
        if (r == 0xffff) return;
        Sound_PlayMenuEffect(1);
        func_ov012_02135b84(o->c, r);
        func_ov012_021364c0(o);
        return;
    }
}
