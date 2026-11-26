#include "types.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; } P;
typedef struct { u32 b0 : 1; u32 b1 : 1; } Q;
typedef struct { u8 a; u8 pad; u16 b; Q q; } A;
typedef struct { u32 x; A *p; u32 c; } B;
extern void func_ov007_0213cc28(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
void MenuWidget_CreateCompositeMenu(u8 a, u16 b, P *p, u32 c)
{
    A s;
    B t;
    MI_CpuFill8(&s, 0, 8);
    s.a = a;
    s.b = b;
    if (p != 0) {
        s.q.b0 = p->b0;
        s.q.b1 = p->b1;
    }
    t.p = &s;
    t.c = c;
    UiObj_Create(0, 0x104, func_ov007_0213cc28, &t);
}
